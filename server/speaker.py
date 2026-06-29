from gtts import gTTS
import os
import time
import platform

def speak(text: str):
    filename = "speech.mp3"
    try:
        tts = gTTS(text=text, lang="en")
        tts.save(filename)

        system = platform.system()
        if system == "Windows":
            os.system(f"start /min {filename}")
        elif system == "Darwin":  # macOS
            os.system(f"afplay {filename}")
        else:  # Linux
            os.system(f"mpg123 {filename}")

        time.sleep(7)
    except Exception as e:
        print(f"❌ Speaker error: {e}")
    finally:
        if os.path.exists(filename):
            os.remove(filename)
