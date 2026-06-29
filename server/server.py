from fastapi import FastAPI, Request, Header, BackgroundTasks
from fastapi.responses import JSONResponse
from datetime import datetime
import os
import requests
import speech_recognition as sr
from openai import OpenAI
from location_processing import guide_visitor
from dotenv import load_dotenv
import json
from speaker import speak
from kec_prmt import prmt

load_dotenv()
GROQ_API_KEY = os.getenv("GROQ_API_KEY")
FIREBASE_URL = os.getenv("FIREBASE_URL")

app = FastAPI()

# ----------------- Directories -----------------
RECORDINGS_DIR = "recordings"
os.makedirs(RECORDINGS_DIR, exist_ok=True)

# ----------------- Globals -----------------
CURRENT_FILE         = None
VISITOR_CONTEXT      = None
CONVERSATION_HISTORY = []

client = OpenAI(
    api_key=GROQ_API_KEY,
    base_url="https://api.groq.com/openai/v1",
)

KEC_SYSTEM_PROMPT = prmt()

# ----------------- Helpers -----------------
def transcribe_audio(file_path):
    recognizer = sr.Recognizer()
    try:
        with sr.AudioFile(file_path) as source:
            audio_data = recognizer.record(source)
            return recognizer.recognize_google(audio_data)
    except sr.UnknownValueError:
        return "Could not understand audio"
    except sr.RequestError as e:
        return f"Speech API error: {e}"
    except Exception as e:
        return f"Transcription error: {e}"

def save_to_firebase(visitor_json):
    try:
        response = requests.post(FIREBASE_URL, json=visitor_json, timeout=8)
        if response.status_code == 200:
            print(f"✅ Saved to Firebase: {visitor_json}")
        else:
            print(f"❌ Firebase error {response.status_code}: {response.text}")
    except Exception as e:
        print(f"❌ Firebase exception: {e}")

def parse_visitor_info(text):
    prompt = (
        'Extract name and purpose from: "' + text + '"'
        ' Return ONLY JSON: {"name": "value", "purpose": "value"}.'
        ' Use no_data if not found. No other text.'
    )
    try:
        response = client.chat.completions.create(
            model="llama-3.3-70b-versatile",  # better at structured output
            messages=[
                {"role": "system", "content": "You output only raw JSON. Nothing else."},
                {"role": "user", "content": prompt}
            ],
            max_tokens=80,
            timeout=10
        )
        result = response.choices[0].message.content.strip()
        print(f"🤖 Raw AI output: {result}")
        return result
    except Exception as e:
        print(f"❌ AI parse error: {e}")
        return '{"name":"no_data","purpose":"no_data"}'

def safe_parse_json(raw, fallback_text=""):
    """Safely parse JSON with fallback to raw text."""
    try:
        return json.loads(raw)
    except:
        try:
            start = raw.find("{")
            end   = raw.rfind("}") + 1
            return json.loads(raw[start:end])
        except:
            return {
                "name":     "no_data",
                "purpose":  "no_data",
                "raw_text": fallback_text  # save transcription as backup
            }

def get_file_path():
    timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
    return os.path.join(RECORDINGS_DIR, f"{timestamp}_audio.wav")

# ----------------- /upload_chunk — Iteration 1 -----------------
@app.post("/upload_chunk")
async def upload_chunk(
    request: Request,
    background_tasks: BackgroundTasks,
    chunk_number: int  = Header(...),
    last_chunk:   bool = Header(False)
):
    global CURRENT_FILE, VISITOR_CONTEXT, CONVERSATION_HISTORY

    try:
        data = await request.body()
    except Exception as e:
        print(f"❌ Client disconnected mid-upload: {e}")
        return JSONResponse({"status": "error", "message": "Upload interrupted"})

    # Reset conversation on new visitor (iteration 1)
    if chunk_number == 0:
        CURRENT_FILE         = get_file_path()
        VISITOR_CONTEXT      = None
        CONVERSATION_HISTORY = []

    mode = "wb" if chunk_number == 0 else "ab"
    with open(CURRENT_FILE, mode) as f:
        f.write(data)

    print(f"✅ Chunk {chunk_number} received ({len(data)} bytes)")

    if not last_chunk:
        return JSONResponse({"status": "partial", "chunk": chunk_number, "bytes": len(data)})

    # --- Process final chunk ---
    print(f"🔊 Transcribing: {CURRENT_FILE}")
    text = transcribe_audio(CURRENT_FILE)
    print(f"📝 Transcription: {text}")

    # Parse visitor info
    raw_json     = parse_visitor_info(text)
    visitor_data = safe_parse_json(raw_json, fallback_text=text)

    # Store context for iterations 2 & 3
    VISITOR_CONTEXT = json.dumps(visitor_data)

    # Save to Firebase with timestamp
    visitor_data["timestamp"] = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    save_to_firebase(visitor_data)

    # Location guidance
    location = guide_visitor(text)
    print(f"📍 Location: {location}")

    background_tasks.add_task(speak, location)

    return JSONResponse({"status": "success", "location_guidance": location})


# ----------------- /upload_chunk1 — Iterations 2 & 3 -----------------
@app.post("/upload_chunk1")
async def upload_chunk1(
    request: Request,
    background_tasks: BackgroundTasks,
    chunk_number: int  = Header(...),
    last_chunk:   bool = Header(False)
):
    global CURRENT_FILE, VISITOR_CONTEXT, CONVERSATION_HISTORY

    try:
        data = await request.body()
    except Exception as e:
        print(f"❌ Client disconnected mid-upload: {e}")
        return JSONResponse({"status": "error", "message": "Upload interrupted"})

    mode = "wb" if chunk_number == 0 else "ab"
    if chunk_number == 0:
        CURRENT_FILE = get_file_path()

    with open(CURRENT_FILE, mode) as f:
        f.write(data)

    print(f"✅ Chunk {chunk_number} received ({len(data)} bytes)")

    if not last_chunk:
        return JSONResponse({"status": "partial", "chunk": chunk_number, "bytes": len(data)})

    # --- Process final chunk ---
    print(f"🔊 Transcribing: {CURRENT_FILE}")
    text = transcribe_audio(CURRENT_FILE)
    print(f"📝 Transcription: {text}")

    ai_text = "I could not process that. Please ask at reception."

    try:
        messages = [{"role": "system", "content": KEC_SYSTEM_PROMPT}]

        # Inject visitor context
        if VISITOR_CONTEXT:
            messages.append({
                "role": "system",
                "content": f"Visitor info: {VISITOR_CONTEXT}"
            })

        # Inject conversation history
        for q, a in CONVERSATION_HISTORY:
            messages.append({"role": "user",      "content": q})
            messages.append({"role": "assistant",  "content": a})

        # Current question
        messages.append({"role": "user", "content": text})

        response = client.chat.completions.create(
            model="llama-3.3-70b-versatile",
            messages=messages,
            max_tokens=100,
            timeout=10
        )
        ai_text = response.choices[0].message.content
        print(f"🤖 AI: {ai_text}")

        CONVERSATION_HISTORY.append((text, ai_text))
        background_tasks.add_task(speak, ai_text)

    except Exception as e:
        print(f"❌ Groq error: {e}")

    # Cleanup audio file
    try:
        if CURRENT_FILE and os.path.exists(CURRENT_FILE):
            os.remove(CURRENT_FILE)
    except Exception as e:
        print(f"❌ File cleanup error: {e}")

    return JSONResponse({"status": "success", "response": ai_text})


@app.post("/tts")
async def text_to_speech(request: Request):
    text = await request.body()
    text_str = text.decode('utf-8')
    print(f"🔊 TTS: {text_str}")
    speak(text_str)
    return {"status": "success", "text": text_str}


# ----------------- Ping -----------------
@app.get("/ping")
async def ping():
    return {"status": "alive", "time": datetime.now().strftime("%Y-%m-%d %H:%M:%S")}

# uvicorn server:app --host 0.0.0.0 --port 8000
