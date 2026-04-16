#include <Arduino.h>
#include <WiFi.h>

// Blynk credentials provided by user.
#define BLYNK_TEMPLATE_ID "TMPL6sINIFevq"
#define BLYNK_TEMPLATE_NAME "testessp"
#define BLYNK_AUTH_TOKEN "x7xomrQeaGU7cimfjSPuk-exQm606O48"

#include <BlynkSimpleEsp32.h>

constexpr uint32_t PC_SERIAL_BAUD = 9600;
constexpr uint32_t UART_FROM_ARDUINO_BAUD = 9600;

// Blynk virtual pin for voltage value.
// In Blynk IoT, virtual pins are V0, V1, ... (not A0).
constexpr uint8_t BLYNK_VPIN_VOLTAGE = V1;

// ESP32 DEVKIT: RX = GPIO3, TX = GPIO1
// Nhận dữ liệu từ Arduino ở chân RX (GPIO3)
// Dùng UART2 với các chân được remap
HardwareSerial ArduinoSerial(2);
BlynkTimer timer;

char wifiSsid[] = "muoi Hoa";
char wifiPass[] = "vanvay9999";

String uartLine;
float latestVoltage = NAN;
bool hasNewVoltage = false;

void sendToBlynk() {
  if (!Blynk.connected() || !hasNewVoltage) {
    return;
  }

  Blynk.virtualWrite(BLYNK_VPIN_VOLTAGE, latestVoltage);
  Serial.print("Blynk V0 <= ");
  Serial.println(latestVoltage, 3);
  hasNewVoltage = false;
}

void handleUartByte(char c) {
  if (c == '\r') {
    return;
  }

  if (c == '\n') {
    uartLine.trim();
    if (!uartLine.isEmpty()) {
      const float parsed = uartLine.toFloat();
      latestVoltage = parsed;
      hasNewVoltage = true;

      Serial.print("RX voltage: ");
      Serial.println(latestVoltage, 3);
    }
    uartLine = "";
    return;
  }

  uartLine += c;
  if (uartLine.length() > 50) {
    uartLine = "";
  }
}

void setup() {
  Serial.begin(PC_SERIAL_BAUD);  // USB Serial để in ra monitor
  delay(1000);
  
  // Cấu hình UART2 nhận dữ liệu từ Arduino ở GPIO3 (RX)
  // Chỉ dùng RX, không dùng TX để tránh xung đột
  ArduinoSerial.begin(UART_FROM_ARDUINO_BAUD, SERIAL_8N1, 3, -1);

  Serial.println("\n=== ESP32 UART Receiver ===");
  Serial.println("Listening on GPIO3 (RX) at 9600 baud");

  Blynk.begin(BLYNK_AUTH_TOKEN, wifiSsid, wifiPass);
  timer.setInterval(1000L, sendToBlynk);
}

void loop() {
  Blynk.run();
  timer.run();

  // Đọc từng byte từ Arduino và parse thành số voltage theo từng dòng.
  while (ArduinoSerial.available() > 0) {
    const char data = static_cast<char>(ArduinoSerial.read());
    handleUartByte(data);
  }
}