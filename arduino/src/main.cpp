#include <Arduino.h>
#include <SoftwareSerial.h>

// Mega2560 Serial1: TX1 = chân 18, RX1 = chân 19
// Dùng Serial1 thay vì SoftwareSerial để ổn định và nhanh hơn
// SoftwareSerial mySerial(2, 3); // Không dùng nữa 

const int sensorPin = A0;

void setup() {
  Serial.begin(9600);   // Debug trên máy tính
  Serial1.begin(9600);  // Gửi dữ liệu sang ESP32 qua TX1 (chân 18)
  Serial.println("Arduino: Da san sang!");
}

void loop() {
  int sensorValue = analogRead(sensorPin);
  float voltage = sensorValue * (5.0 / 1023.0);

  // ĐÓNG GÓI VÀ GỬI qua Serial1 (TX1 chân 18)
  Serial1.println(voltage);

  // In ra màn hình máy tính để kiểm tra
  Serial.print("Da gui sang ESP32: ");
  Serial.println(voltage);

  delay(2000); // 2 giây gửi một lần để tránh làm nghẽn Blynk sau này
}