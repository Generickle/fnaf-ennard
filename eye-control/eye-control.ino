#include <Servo.h>

Servo ServoX;
Servo ServoY;

int leds = 11;

int ServoXPin = 10;
int ServoYPin = 9;
int valX;
int valY;

int JoystickX = 0;
int JoystickY = 1;
int JoystickButton = 2;

void setup() {
  ServoX.attach(ServoXPin);
  ServoY.attach(ServoYPin);

  pinMode(leds, OUTPUT);
  pinMode(JoystickButton, INPUT_PULLUP);
}

void loop() {
  valX = analogRead(JoystickX);
  valY = analogRead(JoystickY);

  valX = map(valX, 0, 1023, 140, 40);
  valY = map(valY, 0, 1023, 140, 40);
  
  ServoX.write(valX);
  ServoY.write(valY);
  
  if (digitalRead(JoystickButton) == LOW) {
    digitalWrite(leds, HIGH);
  } else {
    digitalWrite(leds, LOW);
  }
} 