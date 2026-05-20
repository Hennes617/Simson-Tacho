# Simson GPS-Tacho

Ein minimalistischer digitaler Tacho fuer eine Simson auf Basis eines `ESP32-C3`, eines `BN-220` GPS-Moduls und eines `128x64` OLED-Displays. Die Geschwindigkeit wird direkt aus den GPS-Daten berechnet, daher sind keine Sensoren am Rad und keine mechanischen Umbauten noetig.

## Funktionen

- grosse Geschwindigkeitsanzeige in `km/h`
- Uhrzeit oben rechts
- GPS-Status oben links
- Satellitenanzeige (`SAT xx`)
- OLED-Update in Echtzeit

## Hardware

- `ESP32-C3`
- `BN-220` GPS-Modul
- `SSD1309` OLED `128x64` ueber I2C

## Verdrahtung

### OLED

- `SDA -> GPIO 8`
- `SCL -> GPIO 9`

### GPS

- `BN-220 TX -> GPIO 20` am ESP32-C3 (`GPS_RX`)
- `BN-220 RX -> GPIO 21` am ESP32-C3 (`GPS_TX`)

Die Versorgung (`VCC` und `GND`) muss passend zu deinem Board und zum jeweiligen Modul angeschlossen werden.

## Anzeigeaufbau

- Mitte: aktuelle Geschwindigkeit
- oben links: GPS-Statuspunkt
- oben links daneben: Anzahl der empfangenen Satelliten
- oben rechts: Uhrzeit

GPS-Status:

- leerer Kreis: kein Fix oder keine frischen GPS-Daten
- gefuellter Punkt: GPS-Fix vorhanden

## Projektstruktur

- `Simson-Tacho.ino`: Setup, Pinbelegung, Initialisierung und Hauptloop
- `simson_display.cpp`: Anzeigeaufbau, Zeitformatierung und GPS-Helfer
- `Readme.MD`: Projektdokumentation

Die Trennung in `.ino` und `.cpp` macht den Sketch leichter wartbar und vereinfacht spaetere Erweiterungen wie Logging, Bluetooth oder Navigation.

## Verwendete Libraries

- `U8g2`
- `TinyGPSPlus`
- `Wire` aus dem Arduino-/ESP32-Core

## Inbetriebnahme

1. In der Arduino IDE oder in PlatformIO das passende `ESP32-C3`-Board auswaehlen.
2. Die Libraries `U8g2` und `TinyGPSPlus` installieren.
3. Den Sketch auf den ESP32-C3 flashen.
4. Das Display sollte beim Start `Simson GPS` anzeigen und danach in die Tachoansicht wechseln.
5. Im Freien auf einen GPS-Fix warten.

## Hinweise

- Die Uhrzeit wird im Code aktuell mit einer festen Korrektur von `UTC+2` angezeigt. Falls du Winterzeit oder eine andere Zeitzone brauchst, passe `TIMEZONE_OFFSET_HOURS` in `simson_display.cpp` an.
- Frische GPS-Daten gelten im Sketch fuer `5` Sekunden als gueltig.
- Die Anzeige wird etwa alle `50 ms` aktualisiert.

## Moegliche Erweiterungen

- Maximalgeschwindigkeit speichern
- Fahrten aufzeichnen
- Bluetooth- oder WLAN-Anbindung
- Live-Daten im Browser
- LED-Schaltblitz
- GPS-Tracking oder Navigation
