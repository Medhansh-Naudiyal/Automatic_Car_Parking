#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

int slots = 4;
int buttonPin = 2;

Servo myServo;

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {

  myServo.attach(9);
  myServo.write(0);
  pinMode(8, INPUT);
  pinMode(7, OUTPUT); 
  pinMode(buttonPin, INPUT_PULLUP); 
  lcd.init();          // initialize LCD (ONLY once)
  lcd.backlight();     // turn on light
}


void loop() {
  int state = digitalRead(buttonPin);
    if (state == LOW && slots <4 ) {
      slots = slots+1;
      myServo.write(90);
      delay(2000);
      myServo.write(0);
      delay(300);
      lcd.setCursor(0, 0);
      lcd.clear();
      lcd.print("Slots: ");
      lcd.print(slots);
      lcd.print("   ");
    }
  else {
    lcd.setCursor(0, 0);
    lcd.print("Slots: ");
    lcd.print(slots);
    lcd.print("   ");
    }

  digitalWrite(7,LOW);
  delay(2);
  digitalWrite(7, HIGH);
  delayMicroseconds(10);
  digitalWrite(7,LOW);
  long duration = pulseIn(8, HIGH);
  float distance = duration*0.034/2;

  if (distance <= 10) {
    if (slots == 0) {
      lcd.setCursor(0,0);
      lcd.print("Slots");
      lcd.print(slots); }
    else {
      myServo.write(90);
      delay(2000);
      myServo.write(0);
      slots = slots-1;
      
        
    }
  }
  else{
    lcd.setCursor(0, 0);
    lcd.print("Slots: ");
    lcd.print(slots);
    lcd.print("   ");
  }





}

