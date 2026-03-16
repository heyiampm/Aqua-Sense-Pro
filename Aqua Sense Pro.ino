#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
const int trigPin = 5;
const int echoPin = 18;
const int redLed = 25;
const int yellowLed = 26;
const int greenLed = 27;
const int buzzer = 33;
const int tankDepth = 20; 
const int fullThreshold = 3;

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(buzzer, OUTPUT);
  
  lcd.setCursor(0, 0);
  lcd.print("Smart Tank System");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  long duration;
  int distance;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2; 
  int percentage = map(distance, tankDepth, fullThreshold, 0, 100);
  if (percentage < 0) percentage = 0;
  if (percentage > 100) percentage = 100;

  lcd.setCursor(0, 0);
  lcd.print("Level: ");
  lcd.print(percentage);
  lcd.print("%    ");
  if (percentage <= 30) {
    digitalWrite(redLed, HIGH);
    digitalWrite(yellowLed, LOW);
    digitalWrite(greenLed, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Status: LOW    ");
    noTone(buzzer);
  } 
  else if (percentage > 30 && percentage <= 85) {
    digitalWrite(redLed, LOW);
    digitalWrite(yellowLed, HIGH);
    digitalWrite(greenLed, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Status: MEDIUM ");
    noTone(buzzer);
  } 
  else if (percentage > 85 && percentage < 100) {
    digitalWrite(redLed, LOW);
    digitalWrite(yellowLed, LOW);
    digitalWrite(greenLed, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Status: HIGH   ");
    noTone(buzzer);
  }
  else if (percentage >= 100) {
    digitalWrite(redLed, LOW);
    digitalWrite(yellowLed, LOW);
    digitalWrite(greenLed, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Status: FULL!  ");
    tone(buzzer, 1000); 
    delay(100);
    tone(buzzer, 1500);
    delay(100);
    noTone(buzzer);
  }
  delay(500); 
}