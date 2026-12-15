#include <Servo.h>
#include <DHT.h>

// DHT setup
#define DHTPIN 2
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// Servos
Servo servo1;
Servo servo2;

// LDR pins (UNCHANGED)
int LDR_LEFT = A2;
int LDR_RIGHT = A1;

int pos = 90;

// tuning (UPDATED)
int deadZone = 20;     // more sensitive
int stepSize = 2;      // faster movement
int delayTime = 10;    // faster loop

// faster LDR reading (reduced averaging)
int readLDR(int pin) {
  int sum = 0;
  for (int i = 0; i < 3; i++) {   // reduced from 5 → 3
    sum += analogRead(pin);
  }
  return sum / 3;
}

void setup() {
  Serial.begin(9600);

  servo1.attach(9);
  servo2.attach(10);

  servo1.write(pos);
  servo2.write(pos);

  dht.begin();
}

void loop() {

  int left = readLDR(LDR_LEFT);
  int right = readLDR(LDR_RIGHT);

  int diff = left - right;

  // smoother + faster tracking
  if (abs(diff) > deadZone) {
    if (diff > 0) pos -= stepSize;
    else pos += stepSize;
  }

  pos = constrain(pos, 0, 180);

  servo1.write(pos);
  servo2.write(pos);

  // LDR print (faster)
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 200) {
    lastPrint = millis();

    Serial.print("LDR Left: ");
    Serial.print(left);
    Serial.print(" | LDR Right: ");
    Serial.print(right);
    Serial.print(" | Diff: ");
    Serial.print(diff);
    Serial.print(" | Servo Pos: ");
    Serial.println(pos);
  }

  // DHT reading (same)
  static unsigned long lastDHT = 0;
  if (millis() - lastDHT > 1000) {
    lastDHT = millis();

    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    if (isnan(temp) || isnan(hum)) {
      Serial.println("DHT Error");
    } else {
      Serial.print("Temp: ");
      Serial.print(temp);
      Serial.print(" C | Hum: ");
      Serial.println(hum);
    }
  }

  delay(delayTime);
}
