# Solar Tracking and Weather Monitoring System

Arduino Uno sketch for an academic hardware prototype that compares light on either side of a small solar panel, adjusts a servo position, and reports temperature and humidity over USB serial.

## How it works

- The sketch averages three readings from each of two light-dependent resistors (LDRs). It compares the averages and changes the commanded angle by 2° only when the difference exceeds 20 ADC counts. This dead band helps prevent small fluctuations from moving the servo.
- Both servo outputs receive the same angle, clamped between 0° and 180°. The sketch controls one angle, not two independent axes. The direction of movement depends on the LDR wiring and servo orientation.
- Light readings and the commanded angle are printed roughly every 200 ms. The sketch requests temperature and humidity roughly once a second, but the DHT22 only supplies fresh data about every two seconds. The Adafruit library can return a cached reading between samples.

## Signal connections

| Signal | Arduino Uno pin |
| --- | --- |
| Left LDR voltage divider output | A2 |
| Right LDR voltage divider output | A1 |
| DHT22 data | D2 |
| Servo signal 1 | D9 |
| Servo signal 2 | D10 |

The table shows the sketch's signal assignments. It is not a full power or battery wiring diagram.

## Run the sketch

1. Open [`solar_tracking_weather_monitoring.ino`](solar_tracking_weather_monitoring/solar_tracking_weather_monitoring.ino) in the Arduino IDE.
2. In Library Manager, install **Servo** and **DHT sensor library** by Adafruit, including its **Adafruit Unified Sensor** dependency.
3. Select **Arduino Uno** and the connected port. Upload the sketch and open Serial Monitor at **9600 baud**.
4. Change the relative light at the two LDRs. Check that the position moves in the intended direction and holds near balance. The monitor also shows temperature in °C and relative humidity; it prints `DHT Error` when a read fails.

## What was demonstrated

The project report describes observing a servo response to a change in light and checking the DHT22 output. It does not include a measured energy comparison with a fixed panel. This repository covers sensing and control firmware only, not solar charging or battery management.
