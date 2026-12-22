# RIDESHIELD SMART HELMET

### IoT-Based Smart Helmet for Rider Safety and Accident Detection

RideShield is an IoT-based smart helmet system designed to improve rider safety through real-time monitoring, accident detection, drowsiness detection, alcohol detection, and GPS-based emergency notifications.

The system uses an ESP32 microcontroller to process sensor inputs, control connected devices, and send emergency alerts through Telegram.

## Project Features

- **Helmet Detection:** Detects whether the helmet is being worn using an IR sensor.
- **Alcohol Detection:** Detects alcohol and disables the motor control output.
- **Drowsiness Detection:** Monitors eye-blink activity and detects prolonged eye closure.
- **Accident Detection:** Uses an ADXL345 accelerometer to identify sudden impacts or falls.
- **GPS Tracking:** Retrieves the rider's geographical location using a GPS module.
- **Emergency Notifications:** Sends accident, drowsiness, and alcohol detection alerts through Telegram.
- **Motor Control:** Controls the motor output based on safety conditions.
- **Additional Tyre Support Mechanism:** Uses a servo motor to operate the additional tyre support mechanism on the bike.
- **Manual Reset:** Allows the system to be reset using a physical switch.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| IR Sensor | Helmet detection |
| Eye Blink Sensor | Drowsiness detection |
| Alcohol Sensor | Alcohol detection |
| ADXL345 Accelerometer | Accident and impact detection |
| NEO-6M GPS Module | Location tracking |
| Servo Motor | Additional tyre support mechanism |
| Buzzer | Audio alert |
| LED | Visual indication |
| Reset Switch | Manual system reset |
| Motor Driver / Interface | Motor control |

## Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| IR Sensor | GPIO 14 |
| Eye Blink Sensor | GPIO 27 |
| Alcohol Sensor | GPIO 32 |
| ADXL345 | I2C |
| GPS RX / TX | GPIO 16 / 17 |
| Motor Control | GPIO 26 |
| Servo Motor | GPIO 33 |
| Buzzer | GPIO 25 |
| LED | GPIO 4 |
| Reset Switch | GPIO 13 |

## Software and Libraries

- Arduino IDE
- ESP32 Board Package
- WiFi
- WiFiClientSecure
- UniversalTelegramBot
- ESP32Servo
- TinyGPSPlus
- Adafruit Sensor
- Adafruit ADXL345

## Working Principle

The ESP32 continuously monitors the connected sensors and controls the system based on the detected conditions.

1. The IR sensor checks whether the helmet is being worn.
2. The alcohol sensor detects alcohol and triggers motor lockout.
3. The eye-blink sensor monitors eye closure. Prolonged eye closure triggers a drowsiness alert and stops the motor output.
4. The ADXL345 accelerometer monitors acceleration to detect possible accidents or falls.
5. The GPS module retrieves geographical coordinates.
6. Telegram notifications are sent when specified safety events occur.
7. The servo motor operates the additional tyre support mechanism on the bike.
8. A physical reset switch allows manual system reset.

## Source Code

The complete ESP32 source code is available in the following directory:

[`Source_Code/RideShield.ino`](Source_Code/RideShield.ino)

## Project Demonstration

**Project Video:** Add your demonstration video link here.

## Project Images

Project photographs, hardware setup images, and circuit diagrams will be added to the repository.

## Setup Instructions

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Install all required libraries.
4. Open `Source_Code/RideShield.ino`.
5. Enter your Wi-Fi credentials.
6. Configure your Telegram Bot Token and Chat ID.
7. Select the correct ESP32 board and COM port.
8. Connect the hardware according to the pin configuration.
9. Upload the program to the ESP32.

**Security Note:** Do not publish personal Wi-Fi credentials, Telegram bot tokens, or chat IDs in a public repository.

## Safety Disclaimer

RideShield is an electronic safety prototype developed for rider safety applications. It is not a replacement for a certified protective helmet or an independently validated vehicle safety system. All hardware and safety functions should be properly tested before real-world use.

## Author

**Pranav Krishna**


---

## Project Demonstration

🏍️ **RideShield Smart Helmet – Working Prototype**

📹 [Watch the Project Demonstration on Instagram](https://www.instagram.com/reel/DhQISeDSsLe/?gwpx=MWdxbTNuczB1c3Nwbg==)

GitHub: [@Pranav-electrocodix](https://github.com/Pranav-electrocodic)

---

**RideShield Smart Helmet — Smart Technology for Safer Riding.**
