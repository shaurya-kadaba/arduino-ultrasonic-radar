#include <LiquidCrystal.h>
#include <Servo.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
Servo scanner;

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int SERVO_PIN = 6;

int angle = 15;
int dir = 1;
unsigned long lastStepMs = 0;

long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return -1;
  return (long)(duration * 0.0343f / 2.0f);
}

long medianOfThree(long a, long b, long c) {
  if (a > b) { long t = a; a = b; b = t; }
  if (b > c) { long t = b; b = c; c = t; }
  if (a > b) { long t = a; a = b; b = t; }
  return b;
}

long readFilteredDistanceCm() {
  long samples[3];
  int validCount = 0;

  for (int i = 0; i < 3; i++) {
    long d = readDistanceCm();
    if (d >= 0) {
      samples[validCount++] = d;
    }
    if (i < 2) {
      delay(20);
    }
  }

  if (validCount == 0) return -1;
  if (validCount == 1) return samples[0];
  if (validCount == 2) return (samples[0] + samples[1]) / 2;
  return medianOfThree(samples[0], samples[1], samples[2]);
}

void setup() {
  Serial.begin(115200);
  Serial.println("angle,distance_cm");

  lcd.begin(16, 2);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  scanner.attach(SERVO_PIN);
  scanner.write(angle);

  lcd.print("Radar Sweeping");
}

void loop() {
  unsigned long now = millis();
  if (now - lastStepMs >= 150) {
    lastStepMs = now;

    long d = readFilteredDistanceCm();

    lcd.setCursor(0, 0);
    lcd.print("Ang:     deg    ");
    lcd.setCursor(5, 0);
    lcd.print(angle);

    lcd.setCursor(0, 1);
    lcd.print("Dist:           ");
    lcd.setCursor(6, 1);
    if (d < 0) {
      lcd.print("OUT");
    } else {
      lcd.print(d);
      lcd.print(" cm");
    }

    Serial.print(angle);
    Serial.print(',');
    Serial.println(d);

    angle += dir * 5;
    if (angle >= 165) { angle = 165; dir = -1; }
    if (angle <= 15)  { angle = 15;  dir = 1;  }
    scanner.write(angle);
  }
}
