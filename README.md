# SEMS — Smart Entry Monitoring System

SEMS is an embedded AI-powered entry management system built for Kathmandu Engineering College (KEC). It handles two types of visitors: **staff** (authenticated via fingerprint) and **visitors** (guided via voice interaction). The system runs on an ESP32 microcontroller and communicates with a Python FastAPI server that handles speech recognition, LLM-based AI responses, and Firebase logging.

---

## Demo

▶️ [Watch the demo on YouTube](https://youtube.com/shorts/ndvcsYxyNEA?si=DbmJF5Fc34_aY0B9)

---

## Photos

| Final Device | Internal Wiring |
|---|---|
| ![Final Device](assets/device.jpg) | ![Wiring](assets/wiring.jpg) |

| Visitor Logs | Staff Logs |
|---|---|
| ![Visitor Logs](assets/visitor_logs.jpg) | ![Staff Logs](assets/staff_logs.jpg) |

---

## Features

- **Fingerprint-based staff authentication** — Logs staff entry to Firebase with name, role, and timestamp
- **Voice-guided visitor mode** — Records audio, transcribes speech, extracts visitor info (name & purpose), and provides location guidance
- **AI assistant** — Answers visitor questions about KEC using a context-aware LLM (Llama 3.3 via Groq)
- **Text-to-speech responses** — Spoken feedback via a Python TTS server
- **OLED display feedback** — Real-time status messages on the device
- **Web dashboard (`semsdash`)** — A Progressive Web App (PWA) for monitoring entry logs

---

## Project Structure

```
SEMS/
├── README.md               # Project documentation
├── .gitignore              # Git ignore rules
│
├── assets/                 # Project images for README
│   ├── device.jpg          # Final 3D printed enclosure
│   ├── wiring.jpg          # Internal wiring
│   ├── visitor_logs.jpg    # Dashboard visitor logs
│   └── staff_logs.jpg      # Dashboard staff logs
│
├── main/                   # ESP32 Arduino firmware
│   ├── main.ino            # Entry point — setup & loop
│   ├── config.h            # Pin definitions and server config
│   ├── fingerprint.cpp/h   # Fingerprint sensor logic & staff matching
│   ├── visitor_mode.cpp/h  # Visitor audio capture & server communication
│   ├── firebase_manager.cpp/h  # Firebase REST API logging
│   ├── wifi_manager.cpp/h  # WiFi connection management
│   ├── oled_display.cpp/h  # SSD1306 OLED display utilities
│   ├── mic_i2s.cpp/h       # I2S microphone setup
│   └── mode_switch.cpp/h   # Staff/Visitor mode toggle
│
├── server/                 # Python FastAPI backend
│   ├── server.py           # Main API server (audio upload, transcription, AI)
│   ├── kec_prmt.py         # KEC-specific system prompt for the AI assistant
│   ├── location_processing.py  # Maps visitor purpose to campus location
│   ├── speaker.py          # Text-to-speech output
│   └── .env                # API keys (not committed to version control)
│
└── semsdash/               # Web dashboard (PWA)
    ├── index.html          # Main dashboard UI
    ├── manifest.json       # PWA manifest
    └── sw.js               # Service worker for offline support
```

---

## Hardware Requirements

- ESP32 development board
- Adafruit optical fingerprint sensor (UART)
- INMP441 or similar I2S MEMS microphone
- SSD1306 OLED display (I2C)
- Push button (for switching to visitor mode)

### Pin Configuration

| Component        | Pin |
|------------------|-----|
| OLED SDA         | 21  |
| OLED SCL         | 22  |
| Fingerprint RX   | 18  |
| Fingerprint TX   | 19  |
| Mode Button      | 27  |

---

## Setup

### 1. Server Setup

```bash
cd server
pip install fastapi uvicorn openai speechrecognition requests python-dotenv pyttsx3
```

Create a `.env` file in the `server/` directory:

```env
GROQ_API_KEY=your_groq_api_key_here
FIREBASE_URL=your_firebase_realtime_database_url_here
```

Start the server:

```bash
uvicorn server:app --host 0.0.0.0 --port 8000
```

### 2. Firebase Setup

- Create a Firebase Realtime Database project
- Enable unauthenticated write access (or configure rules as needed)
- Copy the database URL into your `.env` file and into `firebase_manager.cpp`

### 3. ESP32 Firmware Setup

Open `main/` in Arduino IDE. Install the following libraries:

- `Adafruit Fingerprint Sensor Library`
- `Adafruit SSD1306`
- `Adafruit GFX Library`
- `ESP32 Arduino Core`

In `config.h`, set your server's local IP:

```cpp
#define SERVER_IP "YOUR_LAPTOP_IP_HERE"  // Run ipconfig/ifconfig to find this
#define SERVER_PORT 8000
```

In `wifi_manager.cpp`, set your WiFi credentials:

```cpp
#define WIFI_SSID     "your_wifi_name"
#define WIFI_PASSWORD "your_wifi_password"
```

Upload the sketch to your ESP32.

---

## How It Works

### Staff Mode (Default)
1. Device waits for a fingerprint scan
2. On match: displays name and role on OLED, logs to Firebase, and plays a welcome message via TTS
3. On no match: displays error and plays an access denied message

### Visitor Mode (Button Press)
1. Press the button to switch to visitor mode
2. Device prompts the visitor to state their name and purpose
3. Audio is recorded (7 seconds), sent to the server, and transcribed
4. AI extracts visitor info and determines the appropriate campus location
5. Response is spoken aloud and displayed on OLED; visitor data is saved to Firebase
6. Device asks up to 2 follow-up questions, answered by the KEC AI assistant
7. Returns to staff mode automatically

---

## API Endpoints

| Method | Endpoint         | Description                                      |
|--------|------------------|--------------------------------------------------|
| POST   | `/upload_chunk`  | First audio upload — extracts name, purpose, and location |
| POST   | `/upload_chunk1` | Follow-up audio — answered by the KEC AI assistant |
| POST   | `/tts`           | Accepts plain text and plays it via speaker      |
| GET    | `/ping`          | Health check                                     |

---

## Dashboard

The `semsdash/` folder contains a PWA dashboard that can be served as a static site or accessed directly via a browser. It connects to Firebase to display real-time entry logs.

Open `semsdash/index.html` in a browser, or host it on any static file server.

---

## Notes

- The server must be on the same local network as the ESP32
- The Groq API is used for both structured data extraction (visitor info) and conversational AI (KEC assistant)
- Google Speech Recognition is used for audio transcription (requires internet)
- Recording files are stored temporarily in `server/recordings/` and cleaned up after processing
- The `semsdash/` PWA icons and service worker enable offline capability
- The name of the file main should be same as the internal .ino file, that's why both are main
- Keep your own prompt for kecprmt file.

---

## Author

**Dol Raj Giri**
Electronics Engineering Student, Kathmandu Engineering College (KEC), Kalimati, Kathmandu, Nepal.

---

## License

This project was developed for academic purposes at KEC. Please contact the author before reuse or distribution.
