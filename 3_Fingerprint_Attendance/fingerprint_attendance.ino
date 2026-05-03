// IoT Fingerprint Attendance System - Yuvraj Singh Sikarwar
// Hardware: ESP8266 + R307 Fingerprint Sensor

#include <Adafruit_Fingerprint.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

#define WIFI_SSID "YourWiFiName"
#define WIFI_PASS "YourPassword"
#define SERVER_URL "http://yourserver.com/attendance"

SoftwareSerial mySerial(D1, D2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

void setup() {
  Serial.begin(115200);
  finger.begin(57600);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi Connected!");
  Serial.println("Fingerprint Attendance System Ready");
}

void loop() {
  int id = getFingerprintID();
  if (id > 0) {
    Serial.print("Attendance marked for ID: ");
    Serial.println(id);
    sendAttendance(id);
    delay(2000);
  }
}

int getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return -1;
  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return -1;
  p = finger.fingerFastSearch();
  if (p != FINGERPRINT_OK) return -1;
  return finger.fingerID;
}

void sendAttendance(int id) {
  HTTPClient http;
  String url = SERVER_URL + String("?id=") + String(id);
  http.begin(url);
  int code = http.GET();
  Serial.print("Server response: ");
  Serial.println(code);
  http.end();
}
