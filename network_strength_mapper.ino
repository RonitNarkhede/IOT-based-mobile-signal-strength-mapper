#define BLYNK_TEMPLATE_ID "TMPL3lnvaAOpw"
#define BLYNK_TEMPLATE_NAME "WiFi Signal Monitor"
#define BLYNK_AUTH_TOKEN "SFZYX4fgmk8RSlO9b1rOQMCLOuWSlaoo"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <Wire.h>
#include <TinyGPS++.h>
#include <HardwareSerial.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BlynkSimpleEsp32.h>

// WiFi Credentials
char ssid[] = "iQOO Z3 5G";
char pass[] = "Aditya123";

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// GPS
TinyGPSPlus gps;
HardwareSerial gpsSerial(1);

// Signal bars
void drawSignalBars(int rssi, int x) {
  int bars = 0;

  if (rssi > -55) bars = 4;
  else if (rssi > -65) bars = 3;
  else if (rssi > -75) bars = 2;
  else if (rssi > -85) bars = 1;
  else bars = 0;

  for (int i = 0; i < 4; i++) {
    int height = (i + 1) * 5;
    if (i < bars) {
      display.fillRect(x + i*6, 60 - height, 4, height, WHITE);
    } else {
      display.drawRect(x + i*6, 60 - height, 4, height, WHITE);
    }
  }
}

void setup() {
  Serial.begin(115200);

  // ✅ I2C START (IMPORTANT)
  Wire.begin(21, 22);
  delay(1000);

  // ✅ OLED FIRST (fix reset issue)
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED failed");
    while(true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.print("Starting...");
  display.display();

  // GPS
  gpsSerial.begin(9600, SERIAL_8N1, 16, 17);

  // WiFi + Blynk
  WiFi.mode(WIFI_STA);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {

  Blynk.run();

  // GPS read
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  // WiFi Scan
  int n = WiFi.scanNetworks(false, true);

  if (n > 0) {

    String ssid1 = WiFi.SSID(0);
    int rssi1 = WiFi.RSSI(0);

    String ssid2 = (n > 1) ? WiFi.SSID(1) : "N/A";
    int rssi2 = (n > 1) ? WiFi.RSSI(1) : 0;

    // OLED Display
    display.setCursor(0,0);
    display.print("1:");
    display.print(ssid1.substring(0,10));

    display.setCursor(0,10);
    display.print("R1:");
    display.print(rssi1);

    display.setCursor(0,25);
    display.print("2:");
    display.print(ssid2.substring(0,10));

    display.setCursor(0,35);
    display.print("R2:");
    display.print(rssi2);

    drawSignalBars(rssi1, 70);
    drawSignalBars(rssi2, 100);

    // Blynk
    Blynk.virtualWrite(V0, rssi1);
    Blynk.virtualWrite(V1, rssi2);
    Blynk.virtualWrite(V2, ssid1);
    Blynk.virtualWrite(V3, ssid2);
  }

  // GPS
  if (gps.location.isValid()) {
    float lat = gps.location.lat();
    float lng = gps.location.lng();

    display.setCursor(0,50);
    display.print("Lat:");
    display.print(lat, 2);

    Blynk.virtualWrite(V4, lat);
    Blynk.virtualWrite(V5, lng);
  } else {
    display.setCursor(0,50);
    display.print("GPS...");
  }

  display.display();

  delay(500);
}