// Women Safety Device - GPS + GSM - Yuvraj Singh Sikarwar
// Hardware: Arduino + NEO-6M GPS + SIM800L GSM

#include <TinyGPS++.h>
#include <SoftwareSerial.h>

SoftwareSerial gpsSerial(4, 3);
SoftwareSerial gsmSerial(7, 8);
TinyGPSPlus gps;

#define PANIC_BUTTON 2
#define EMERGENCY_NUMBER "+91XXXXXXXXXX"

void setup() {
  Serial.begin(9600);
  gpsSerial.begin(9600);
  gsmSerial.begin(9600);
  pinMode(PANIC_BUTTON, INPUT_PULLUP);
  Serial.println("Women Safety Device Ready");
}

void loop() {
  while (gpsSerial.available())
    gps.encode(gpsSerial.read());
  if (digitalRead(PANIC_BUTTON) == LOW) {
    Serial.println("ALERT! Sending SOS...");
    sendSOS();
    delay(5000);
  }
}

void sendSOS() {
  float lat = gps.location.lat();
  float lng = gps.location.lng();
  String msg = "SOS! Help needed! Location: ";
  msg += "https://maps.google.com/?q=";
  msg += String(lat, 6);
  msg += ",";
  msg += String(lng, 6);
  gsmSerial.println("AT+CMGF=1");
  delay(1000);
  gsmSerial.println("AT+CMGS=\"" + String(EMERGENCY_NUMBER) + "\"");
  delay(1000);
  gsmSerial.println(msg);
  delay(1000);
  gsmSerial.write(26);
  Serial.println("SOS Sent: " + msg);
}
