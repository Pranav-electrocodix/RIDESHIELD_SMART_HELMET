
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ESP32Servo.h>
#include <TinyGPSPlus.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include <math.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

#define BOT_TOKEN "YOUR_TELEGRAM_BOT_TOKEN"
#define CHAT_ID "YOUR_TELEGRAM_CHAT_ID"

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

TinyGPSPlus gps;
HardwareSerial gpsSerial(2);

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

#define IR_SENSOR 14
#define BLINK_SENSOR 27
#define MOTOR_PIN 26
#define SERVO_PIN 33
#define BUZZER_PIN 25
#define LED_PIN 4
#define RESET_SWITCH 13
#define ALCOHOL_SENSOR 32

Servo myServo;

bool servoMoved = false;
bool messageSent = false;
bool fallMessageSent = false;
bool alcoholMessageSent = false;
bool systemLocked = false;

unsigned long eyeClosedStart = 0;

void setup() {

    Serial.begin(115200);

    pinMode(IR_SENSOR, INPUT);
    pinMode(BLINK_SENSOR, INPUT);
    pinMode(MOTOR_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(LED_PIN, OUTPUT);
    pinMode(RESET_SWITCH, INPUT_PULLUP);
    pinMode(ALCOHOL_SENSOR, INPUT);

    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);

    myServo.attach(SERVO_PIN);
    myServo.write(0);

    digitalWrite(MOTOR_PIN, LOW);

    gpsSerial.begin(9600, SERIAL_8N1, 16, 17);

    Wire.begin();

    if (!accel.begin()) {
        Serial.println("ADXL345 Not Detected");
    }
    else {
        accel.setRange(ADXL345_RANGE_16_G);
        Serial.println("ADXL345 Ready");
    }

    WiFi.begin(ssid, password);

    Serial.print("Connecting to WiFi");

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    client.setInsecure();

    Serial.println("\nWiFi Connected");
    Serial.println("Smart Vehicle System Ready");
}

void loop() {

    if (digitalRead(RESET_SWITCH) == LOW) {

        Serial.println("Manual Reset Activated");

        systemLocked = false;
        messageSent = false;
        servoMoved = false;
        alcoholMessageSent = false;
        eyeClosedStart = 0;

        myServo.write(0);
    }

    if (digitalRead(ALCOHOL_SENSOR) == HIGH) {

        digitalWrite(MOTOR_PIN, LOW);

        digitalWrite(LED_PIN, HIGH);
        digitalWrite(BUZZER_PIN, HIGH);

        if (!alcoholMessageSent) {

            bot.sendMessage(
                CHAT_ID,
                "Alcohol Detected! Vehicle Cannot Start.",
                ""
            );

            alcoholMessageSent = true;
        }

        Serial.println("Alcohol Detected - Motor Locked");
        return;
    }

    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    alcoholMessageSent = false;

    while (gpsSerial.available()) {
        gps.encode(gpsSerial.read());
    }

    sensors_event_t event;
    accel.getEvent(&event);

    float totalAcc = sqrt(
        event.acceleration.x * event.acceleration.x +
        event.acceleration.y * event.acceleration.y +
        event.acceleration.z * event.acceleration.z
    );

    Serial.print("Total Acc: ");
    Serial.println(totalAcc);

    if (totalAcc > 18 && !fallMessageSent) {

        digitalWrite(MOTOR_PIN, LOW);

        for (int i = 0; i < 5; i++) {

            digitalWrite(LED_PIN, HIGH);
            digitalWrite(BUZZER_PIN, HIGH);
            delay(200);

            digitalWrite(LED_PIN, LOW);
            digitalWrite(BUZZER_PIN, LOW);
            delay(200);
        }

        String fallMessage = "FALL DETECTED!\n";

        if (gps.location.isValid()) {

            fallMessage += "Location:\nhttps://maps.google.com/?q=";
            fallMessage += String(gps.location.lat(), 6);
            fallMessage += ",";
            fallMessage += String(gps.location.lng(), 6);
        }
        else {
            fallMessage += "GPS Signal Not Available";
        }

        bot.sendMessage(CHAT_ID, fallMessage, "");

        fallMessageSent = true;
    }

    if (totalAcc < 12) {
        fallMessageSent = false;
    }

    bool irStatus = digitalRead(IR_SENSOR);
    bool blinkStatus = digitalRead(BLINK_SENSOR);

    if (irStatus == HIGH) {

        digitalWrite(MOTOR_PIN, LOW);
        Serial.println("IR Not Active - Vehicle OFF");
    }

    else {

        if (blinkStatus == LOW) {

            if (eyeClosedStart == 0) {
                eyeClosedStart = millis();
            }

            if (millis() - eyeClosedStart > 4000) {

                digitalWrite(MOTOR_PIN, LOW);
                systemLocked = true;

                for (int i = 0; i < 3; i++) {

                    digitalWrite(LED_PIN, HIGH);
                    digitalWrite(BUZZER_PIN, HIGH);
                    delay(200);

                    digitalWrite(LED_PIN, LOW);
                    digitalWrite(BUZZER_PIN, LOW);
                    delay(200);
                }

                if (!servoMoved) {
                    myServo.write(90);
                    servoMoved = true;
                }

                if (!messageSent) {

                    String locationMessage =
                        "Sleep Detected! Vehicle Stopped.\n";

                    if (gps.location.isValid()) {

                        locationMessage +=
                            "Location:\nhttps://maps.google.com/?q=";

                        locationMessage +=
                            String(gps.location.lat(), 6);

                        locationMessage += ",";

                        locationMessage +=
                            String(gps.location.lng(), 6);
                    }
                    else {
                        locationMessage +=
                            "GPS Signal Not Available";
                    }

                    bot.sendMessage(
                        CHAT_ID,
                        locationMessage,
                        ""
                    );

                    messageSent = true;
                }

                Serial.println("Sleep Detected - Vehicle Stopped");
            }
        }

        else {

            eyeClosedStart = 0;

            if (!systemLocked) {

                digitalWrite(MOTOR_PIN, HIGH);
                Serial.println("Vehicle Running");
            }

            messageSent = false;
        }
    }

    delay(300);
}
