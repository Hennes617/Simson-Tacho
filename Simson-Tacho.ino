#include <Wire.h>
#include <U8g2lib.h>
#include <TinyGPSPlus.h>

#define OLED_SDA 8
#define OLED_SCL 9

#define GPS_RX 20
#define GPS_TX 21

TinyGPSPlus gps;
HardwareSerial gpsSerial(1);

// SSD1309 128x64 I2C
U8G2_SSD1309_128X64_NONAME2_F_HW_I2C u8g2(
  U8G2_R0,
  U8X8_PIN_NONE
);

unsigned long lastGpsData = 0;

void setup() {

  Serial.begin(115200);

  Wire.begin(OLED_SDA, OLED_SCL);

  u8g2.begin();

  // Maximaler OLED Kontrast
  u8g2.setContrast(255);

  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  u8g2.clearBuffer();

  u8g2.setFont(u8g2_font_6x12_tf);

  u8g2.drawStr(20, 25, "Simson GPS");

  u8g2.sendBuffer();

  delay(1000);
}

void loop() {

  // GPS Daten lesen
  while (gpsSerial.available()) {

    char c = gpsSerial.read();

    gps.encode(c);

    lastGpsData = millis();
  }

  bool gpsData =
    (millis() - lastGpsData) < 5000;

  bool gpsFix =
    gps.location.isValid();

  int speed =
    gps.speed.isValid()
    ? round(gps.speed.kmph())
    : 0;

  u8g2.clearBuffer();

  // GPS Punkt oben links
  if (gpsData && gpsFix) {

    u8g2.drawDisc(4, 4, 3);

  } else {

    u8g2.drawCircle(4, 4, 3);
  }

  // Zeit oben rechts
  u8g2.setFont(u8g2_font_5x8_tf);

  if (
    gpsData &&
    gps.time.isValid()
  ) {

    int hour =
      gps.time.hour() + 2;

    if (hour >= 24)
      hour -= 24;

    char timeText[16];

    sprintf(
      timeText,
      "%02d:%02d:%02d",
      hour,
      gps.time.minute(),
      gps.time.second()
    );

    // Ganz rechts
    int width =
      u8g2.getStrWidth(timeText);

    u8g2.drawStr(
      124 - width,
      8,
      timeText
    );

  } else {

    u8g2.drawStr(80, 8, "--:--:--");
  }

  // Große Speed Anzeige
  u8g2.setFont(u8g2_font_logisoso38_tn);

  char speedText[5];

  sprintf(speedText, "%d", speed);

  int width =
    u8g2.getStrWidth(speedText);

  int x =
    (128 - width) / 2;

  u8g2.drawStr(x, 50, speedText);

  // km/h unten
  u8g2.setFont(u8g2_font_6x12_tf);

  u8g2.drawStr(48, 63, "km/h");

  u8g2.sendBuffer();

  delay(50);
}