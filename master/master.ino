/*
  Simulasi Sistem Motor Listrik - MASTER
  Dibuat oleh : Mohamad Zulfa Zakariya
  Board       : Arduino Nano
*/

#include <Wire.h>

#define SLAVE_ADDR 8

#define POT_PIN A1
#define ROCKER_PIN 2
#define SLIDE_PIN 3
#define PB1 4
#define PB2 5
#define PB3 6

int lastPotValue = -1;
int lastSlideState = -1;
int lastRockerState = -1;
int lastPB1 = -1;
int lastPB2 = -1;
int lastPB3 = -1;

void setup() {
  Wire.begin();
  Serial.begin(9600);

  pinMode(ROCKER_PIN, INPUT);
  pinMode(SLIDE_PIN, INPUT);
  pinMode(PB1, INPUT);
  pinMode(PB2, INPUT);
  pinMode(PB3, INPUT);

}

void loop() {
  int rockerState = digitalRead(ROCKER_PIN);
  int slideState = digitalRead(SLIDE_PIN);
  int potValue = 0;
  int pb1State = digitalRead(PB1);
  int pb2State = digitalRead(PB2);
  int pb3State = digitalRead(PB3);

    if (rockerState == 1) {
      int rawPot = analogRead(POT_PIN);
      potValue = map(rawPot, 0, 1023, 0, 250);
    }

  if (potValue != lastPotValue || slideState != lastSlideState || rockerState != lastRockerState ||
      pb1State != lastPB1 || pb2State != lastPB2 || pb3State != lastPB3) {

        Wire.beginTransmission(SLAVE_ADDR);
        Wire.write(highByte(potValue));
        Wire.write(lowByte(potValue));
        Wire.write(slideState);
        Wire.write(rockerState);
        Wire.write(pb1State);
        Wire.write(pb2State);
        Wire.write(pb3State);
        Wire.endTransmission();

        lastPotValue = potValue;
        lastSlideState = slideState;
        lastRockerState = rockerState;
        lastPB1 = pb1State;
        lastPB2 = pb2State;
        lastPB3 = pb3State;
    }

    Serial.print("Rocker: "); Serial.print(rockerState);
    Serial.print(" | Pot: "); Serial.print(potValue);
    Serial.print(" | Slide: "); Serial.print(slideState);
    Serial.print(" | PB1: "); Serial.print(pb1State);
    Serial.print(" | PB2: "); Serial.print(pb2State);
    Serial.print(" | PB3: "); Serial.println(pb3State);

    delay(200);
}
