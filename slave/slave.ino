/*
  Simulasi Sistem Motor Listrik - SLAVE
  Dibuat oleh : Mohamad Zulfa Zakariya
  Board       : Arduino Nano
  
  Library: LiquidCrystal I2C
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SLAVE_ADDR 8
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int LED1 = 9;
const int LED2 = 8;
const int LED3 = 7;
const int LED4 = 6;
const int LED5 = 5;
const int LED6 = 3;

const int LED7 = 4;
const int BUZZER = 10;
const int LED8 = 2;

volatile int potValueISR = 0;
volatile bool modeChargingISR = false;
volatile bool rockerISR = false;
volatile bool pb1ISR = false;
volatile bool pb2ISR = false;
volatile bool pb3ISR = false;
volatile bool newData = false;

int potValue = 0;
bool modeCharging = false;
bool rockerState = false;
bool pb1State = false;
bool pb2State = false;
bool pb3State = false;

int lastPotValue = -1;
bool engineOn = false;
bool engineOnPrev = false;
bool showingEngineOn = false;
bool speedBatDisplayed = false;
unsigned long engineOnTime = 0;

float batteryPercentF = 100.0;
int lastBatteryDisplayed = -1;
unsigned long lastBatteryUpdate = 0;
const unsigned long BATTERY_INTERVAL = 1000;

const int POT_THRESHOLD = 2;
const unsigned long ENGINE_ON_DELAY = 500;

const unsigned long BACKLIGHT_OFF_DELAY = 2000;
unsigned long lastEngineOnTime = 0;
bool backlightState = true;

bool speedEnabled = false;
bool ledState[9] = {false,false,false,false,false,false,false,false,false};
unsigned long lastPBTime[3] = {0,0,0};
const unsigned long PB_DELAY = 500;

void receiveEvent(int numBytes) {
  if (Wire.available() >= 7) {
    byte highByteVal = Wire.read();
    byte lowByteVal = Wire.read();
    potValueISR = (highByteVal << 8) | lowByteVal;
    modeChargingISR = (Wire.read() != 0);
    rockerISR = (Wire.read() != 0);
    pb1ISR = (Wire.read() != 0);
    pb2ISR = (Wire.read() != 0);
    pb3ISR = (Wire.read() != 0);
    newData = true;
  }
}

void setup() {
  Wire.begin(SLAVE_ADDR);
  Wire.onReceive(receiveEvent);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(2,0);
  lcd.print("SELEKSI LKS");
  lcd.setCursor(2,1);
  lcd.print("ELECTRONICS");
  delay(2000);

  lcd.clear();
  digitalWrite(BUZZER, HIGH);
  delay(100);
  digitalWrite(BUZZER, LOW);

  lcd.setCursor(0,0);
  lcd.print("KAB. TULUNGAGUNG");
  lcd.setCursor(0,1);
  lcd.print("NAMA: TIM JURI");
  delay(2000);

    lcd.clear();
    lcd.setCursor(3,0);
    lcd.print("ENGINE OFF");
    lcd.setCursor(0,1);
    lcd.print("                ");

    int leds[] = {LED1,LED2,LED3,LED4,LED5,LED6,LED7,LED8};
    for(int i=0;i<8;i++) pinMode(leds[i], OUTPUT);
    pinMode(BUZZER, OUTPUT);

    for(int i=0;i<8;i++) digitalWrite(LED1+i, LOW);
    digitalWrite(BUZZER, LOW);
}

void updateLEDs(int speed, bool batteryOK, bool engine) {
  bool led1 = false, led2=false, led3=false, led4=false, led5=false, led6=false;

    if(modeCharging) {
      led1=led2=led3=led4=led5=led6=false;
    } else if(engine) {
      led6 = (speed==0 && batteryOK);
      led1 = (speed>=10);
      led2 = (speed>50);
      led3 = (speed>100);
      led4 = (speed>150);
      led5 = (speed>200);
    }

  if(ledState[0]!=led1){ digitalWrite(LED1,led1); ledState[0]=led1;}
  if(ledState[1]!=led2){ digitalWrite(LED2,led2); ledState[1]=led2;}
  if(ledState[2]!=led3){ digitalWrite(LED3,led3); ledState[2]=led3;}
  if(ledState[3]!=led4){ digitalWrite(LED4,led4); ledState[3]=led4;}
  if(ledState[4]!=led5){ digitalWrite(LED5,led5); ledState[4]=led5;}
  if(ledState[5]!=led6){ digitalWrite(LED6,led6); ledState[5]=led6;}
}

void loop() {
  unsigned long now = millis();

    if(newData){
      noInterrupts();

      modeCharging = modeChargingISR;
      rockerState = rockerISR;
      potValue = potValueISR;
      pb1State = pb1ISR;
      pb2State = pb2ISR;
      pb3State = pb3ISR;
      newData=false;
      interrupts();
  }

  engineOn = rockerState;

  if(now - lastBatteryUpdate >= BATTERY_INTERVAL){
    lastBatteryUpdate = now;
    if(modeCharging && batteryPercentF<100.0){
      batteryPercentF+=8.0;
      if(batteryPercentF>100.0) batteryPercentF=100.0;
    } else if(!modeCharging && engineOn && potValue>0){
      int consumption=0;
      if(potValue<=50) consumption=2;
      else if(potValue<=100) consumption=5;
      else if(potValue<=150) consumption=8;
      else if(potValue<=200) consumption=10;
      else if(potValue<=250) consumption=15;
      batteryPercentF-=consumption;
      if(batteryPercentF<0) batteryPercentF=0;
    }
  }

  int batteryPercent = (int)batteryPercentF;
  speedEnabled = !modeCharging && batteryPercentF>0;
  if(!speedEnabled) potValue=0;

  if(!engineOn){
    if(engineOnPrev || lastPotValue!=0){
      lcd.setCursor(0,0);
      lcd.print("               ");
      lcd.setCursor(3,0);
      lcd.print("ENGINE OFF");
      lcd.setCursor(0,1);
      lcd.print("               ");
      lastPotValue=0;
      engineOnPrev=false;
      showingEngineOn=false;
      speedBatDisplayed=false;
      lastBatteryDisplayed=-1;
    }
  } else {

      if(!engineOnPrev){
        lcd.setCursor(0,0);
        lcd.print("               ");
        lcd.setCursor(3,0);
        lcd.print("ENGINE ON");
        engineOnTime=now;
        showingEngineOn=true;
        speedBatDisplayed=false;
      }
      engineOnPrev=true;
  }

  if(engineOn) lastEngineOnTime=now;

  if(showingEngineOn && (now-engineOnTime>=ENGINE_ON_DELAY)){
    showingEngineOn=false;
    speedBatDisplayed=true;
    lcd.setCursor(0,0);
    lcd.print("                ");
    lcd.setCursor(0,0);
    lcd.print("SPEED: ");
    lcd.print(potValue);
    lcd.print(" km/j");
    lastPotValue=potValue;
    lcd.setCursor(0,1);
    lcd.print("                ");
    lcd.setCursor(0,1);
    lcd.print("BAT: ");
    lcd.print(batteryPercent);
    lcd.print(" %");
    lastBatteryDisplayed=batteryPercent;
  }

  if(speedBatDisplayed && abs(potValue-lastPotValue)>=POT_THRESHOLD){
    lcd.setCursor(0,0);
    lcd.print("                ");
    lcd.setCursor(0,0);
    lcd.print("SPEED: ");
    lcd.print(potValue);
    lcd.print(" km/j");
    lastPotValue=potValue;
  }

  if(speedBatDisplayed && batteryPercent!=lastBatteryDisplayed){
    lcd.setCursor(0,1);
    lcd.print("                ");

      lcd.setCursor(0,1);
      lcd.print("BAT: ");
      lcd.print(batteryPercent);
      lcd.print(" %");
      lastBatteryDisplayed=batteryPercent;
  }

  updateLEDs(potValue, speedEnabled, engineOn);

  if(engineOn && !modeCharging && batteryPercent>0){
    if(pb1State){
      if(now - lastPBTime[0] >= PB_DELAY){
        ledState[6] = !ledState[6];
        digitalWrite(LED7, ledState[6]);
        lastPBTime[0] = now;
      }
    } else {
      ledState[6] = false;
      digitalWrite(LED7, LOW);
    }

      if(pb2State){
        if(now - lastPBTime[1] >= PB_DELAY){
          ledState[7] = !ledState[7];
          digitalWrite(BUZZER, ledState[7]);
          lastPBTime[1] = now;
        }
      } else {
        ledState[7] = false;
        digitalWrite(BUZZER, LOW);
      }

    if(pb3State){
      if(now - lastPBTime[2] >= PB_DELAY){
        ledState[8] = !ledState[8];
        digitalWrite(LED8, ledState[8]);
        lastPBTime[2] = now;
      }
    } else {
      ledState[8] = false;
      digitalWrite(LED8, LOW);
    }
  } else {
    digitalWrite(LED7, LOW);
    digitalWrite(LED8, LOW);
    digitalWrite(BUZZER, LOW);
    ledState[6]=ledState[7]=ledState[8]=false;
  }

  if(now - lastEngineOnTime >= BACKLIGHT_OFF_DELAY && backlightState){
    lcd.noBacklight();
    backlightState=false;
  } else if(engineOn && !backlightState){
    lcd.backlight();
    backlightState=true;
  }
}
