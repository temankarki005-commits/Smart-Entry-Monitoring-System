# Smart Entry Monitoring System (SEMS) 🚪🤖

An intelligent, cloud-connected hybrid entry monitoring and staff authentication system. Developed as an Engineering Minor Project at the **Department of Electronics, Communication and Information Engineering, Kathmandu Engineering College (KEC), Tribhuvan University**.

The system utilizes an **ESP32-WROVER-E** microcontroller to provide dual-mode operations: secure biometric staff authentication and an interactive, AI-powered voice assistant to guide and log visitors in real-time.

---

## 🌟 Key Features

* **Biometric Staff Authentication (Staff Mode):** Uses the R307 optical fingerprint sensor for fast and secure local matching.
  * Correct identification rate: **96%** (tested over 150 attempts with 30 enrolled staff)
  * False Acceptance Rate (FAR): **0%** (ensuring robust security)
  * False Rejection Rate (FRR): **4%** (primarily due to moisture or physical misalignment)
  * Authentication response time: **~1 second**
* **AI-Powered Voice Assistant (Visitor Mode):** Activated via a physical push button. Captures voice input using an INMP441 digital microphone and processes natural conversations.
  * Transcription accuracy (Google STT): **96%** in low-noise environments
  * Conversational processing: **Groq Cloud API (Llama models)** for context-aware dialog with up to 2 follow-up questions
  * Audio feedback: Generates voice responses using Google Text-to-Speech (gTTS) played over a Bluetooth speaker
* **Real-time Database Integration:** Stores all logs in a serverless **Firebase Realtime Database** with under **300ms** write latency.
* **Progressive Web Application (PWA) Dashboard:** Provides password-protected real-time administrative access to monitor and manage logs with **1-2 seconds** synchronization latency.

---

## 🛠️ System Architecture & Tech Stack

```mermaid
graph TD
    A[Visitor] -->|Voice Input| B[INMP441 I2S Mic]
    C[Staff Member] -->|Fingerprint Scan| D[R307 Sensor]
    B -->|Digital PCM| E[ESP32 WROVER-E]
    D -->|Local Matching| E
    E -->|Audio WAV Chunk| F[Python Server]
    F -->|Google STT| G[Google Cloud API]
    F -->|Context-aware Dialog| H[Groq API / Llama]
    F -->|Voice Output| I[gTTS]
    I -->|Bluetooth Audio| J[Bluetooth Speaker]
    E -->|Text Feedback| K[1.3 OLED Display]
    F -->|Log Synced| L[Firebase Realtime Database]
    L -->|Real-time View| M[PWA Dashboard]
```

### Hardware Components
1. **Microcontroller:** ESP32-WROVER-E (equipped with dual-core processor and 8MB PSRAM)
2. **Biometric Module:** R307 Optical Fingerprint Sensor
3. **Audio Capture:** INMP441 Digital I2S MEMS Microphone
4. **Display:** 1.3" I2C OLED Display (SH1106 / SSD1306, 128x64)
5. **Voltage Regulator:** LM2596 DC-DC Step-Down Buck Converter (12V to 5V)
6. **Audio Output:** Portable Bluetooth Speaker (utilizing A2DP audio profile)
7. **Input Controls:** Physical Push Button (for manually switching to Visitor Mode)

### Software & Cloud Infrastructure
* **Edge Firmware:** C++ (Arduino IDE)
* **Backend Server:** Python (FastAPI / Flask) for API orchestration and audio parsing
* **Cloud APIs:** Google Speech-to-Text, Groq API (Conversational AI), Google Text-to-Speech (gTTS)
* **Real-time Backend:** Firebase Realtime Database
* **Administration Interface:** Progressive Web Application (PWA) built with HTML5, CSS3, and JavaScript (ES6)

---

## 🔌 ESP32 Pin Configuration

The circuit setup utilizes the following hardware connections on the ESP32:

| Module / Device | ESP32 Pin | Description |
| :--- | :--- | :--- |
| **OLED Display (I2C)** | SDA $\rightarrow$ 21, SCL $\rightarrow$ 22 | 3.3V or 5V logic OK |
| **Fingerprint Sensor** | RX $\rightarrow$ 18, TX $\rightarrow$ 19 | HardwareSerial(2); 3.3V logic |
| **Push Button (Mode)** | GPIO 27 | INPUT_PULLUP; active LOW |
| **I2S Microphone** | WS $\rightarrow$ 25, SD $\rightarrow$ 33, SCK $\rightarrow$ 26 | I2S_NUM_0; 3.3V logic |
| **ESP32 GND** | GND | Common ground for all components |

---

## 📂 Repository Structure

```text
Smart-Entry-Monitoring-System/
│
├── firmware/                 # Arduino/ESP32 edge code
│   └── src/
│       └── esp32_firmware.ino
│
├── server/                   # Python backend server
│   ├── app.py
│   ├── requirements.txt
│   └── .env.example          # Sample environment variables file
│
├── web-app/                  # PWA Dashboard frontend code
│   ├── index.html
│   ├── app.js
│   ├── manifest.json
│   └── styles.css
│
└── README.md                 # Project documentation
```

---

## 🚀 Setup and Installation

### 1. Hardware Calibration
Set up the circuit configuration as detailed in the **ESP32 Pin Configuration** table. Use the LM2596 buck converter to supply a stable 5V output to the R307 fingerprint scanner.

### 2. Edge Firmware Compilation
1. Navigate to the `firmware/src/` directory.
2. Open the code in the Arduino IDE.
3. Install the required libraries: `Adafruit_SSD1306`, `Adafruit_Fingerprint`, and standard I2S drivers.
4. Input your local Wi-Fi credentials and Firebase RTDB database secrets in the configuration variables.
5. Compile and upload the sketch to your ESP32-WROVER-E module.

### 3. Deploying the Python Server
1. Go to the `server/` directory.
2. Install dependencies:
   ```bash
   pip install -r requirements.txt
   ```
3. Set up your `.env` configuration file inside the `server` directory:
   ```env
   GROQ_API_KEY=your_groq_api_key
   GOOGLE_APPLICATION_CREDENTIALS=path_to_your_google_cloud_credentials.json
   FIREBASE_DB_URL=your_firebase_realtime_db_url
   ```
4. Start the server application:
   ```bash
   python app.py
   ```

### 4. Hosting the PWA Dashboard
1. Deploy the contents of the `web-app/` directory using static hosting services (e.g., GitHub Pages, Vercel, or Firebase Hosting).
2. Configure your Firebase project's web configuration within `app.js` to initialize live synchronization.

---

## 👥 Project Team

We are a group of undergraduate students pursuing our Bachelor's in Electronics, Communication and Information Engineering:

* **Dol Raj Giri** (IOE Roll No: KAT079BEI015)
* **Nayan Karki** (IOE Roll No: KAT079BEI019)
* **Nozomi Giri** (IOE Roll No: KAT079BEI020)
* **Yangchen Lama** (IOE Roll No: KAT079BEI048)

### Guided By:
* **Project Supervisor:** Er. Smriti Nakarmi
* **Project Coordinator:** Er. Dhawa Sang Dong
