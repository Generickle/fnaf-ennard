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

// Variables for tap detection
int buttonState = HIGH;
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;
int tapCount = 0;
unsigned long tapTimer = 0;
unsigned long tapTimeout = 500; // Time window for multiple taps (ms)
bool tapProcessed = false;

// Variables for sequences
bool terrorSequenceActive = false;
unsigned long sequenceStartTime = 0;
bool blinkSequenceActive = false;
unsigned long blinkStartTime = 0;
int blinkCount = 0;
bool ledState = false;

void setup() {
  ServoX.attach(ServoXPin);
  ServoY.attach(ServoYPin);
  pinMode(leds, OUTPUT);
  pinMode(JoystickButton, INPUT_PULLUP);
  Serial.begin(9600); // For debugging
}

void loop() {
  // Read joystick values and control servos (only if not in terror sequence)
  if (!terrorSequenceActive) {
    valX = analogRead(JoystickX);
    valY = analogRead(JoystickY);
    valX = map(valX, 0, 1023, 140, 40);
    valY = map(valY, 0, 1023, 140, 40);
    ServoX.write(valX);
    ServoY.write(valY);
  }
  
  // Handle button tap detection
  handleButtonTaps();
  
  // Handle active sequences
  handleBlinkSequence();
  handleTerrorSequence();
}

void handleButtonTaps() {
  int reading = digitalRead(JoystickButton);
  
  // Debounce the button
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      
      // Button was pressed (LOW)
      if (buttonState == LOW) {
        tapCount++;
        tapTimer = millis();
        tapProcessed = false;
      }
    }
  }
  
  // Check if tap timeout has expired
  if (tapCount > 0 && !tapProcessed && (millis() - tapTimer) > tapTimeout) {
    processTaps();
    tapCount = 0;
    tapProcessed = true;
  }
  
  lastButtonState = reading;
}

void processTaps() {
  Serial.print("Detected ");
  Serial.print(tapCount);
  Serial.println(" tap(s)");
  
  switch (tapCount) {
    case 1:
      // Single tap - restart Arduino
      singleTap();
      break;
    case 2:
      // Double tap - blink LED
      doubleTap();
      break;
    case 3:
      // Triple tap - terror sequence
      tripleTap();
      break;
    default:
      // More than 3 taps, treat as triple tap
      tripleTap();
      break;
  }
}

void singleTap() {
  Serial.println("Single tap - Restarting Arduino...");
  // Flash LED to indicate restart
  for (int i = 0; i < 3; i++) {
    digitalWrite(leds, HIGH);
    delay(100);
    digitalWrite(leds, LOW);
    delay(100);
  }
  // Software reset
  asm volatile ("  jmp 0");
}

void doubleTap() {
  Serial.println("Double tap - Starting blink sequence");
  blinkSequenceActive = true;
  blinkStartTime = millis();
  blinkCount = 0;
  terrorSequenceActive = false; // Stop terror sequence if active
}

void tripleTap() {
  Serial.println("Triple tap - Starting terror sequence!");
  terrorSequenceActive = true;
  sequenceStartTime = millis();
  blinkSequenceActive = false; // Stop blink sequence if active
}

void handleBlinkSequence() {
  if (!blinkSequenceActive) return;
  
  unsigned long currentTime = millis();
  
  // Blink LED every 200ms for 10 times (2 seconds total)
  if ((currentTime - blinkStartTime) % 200 < 100) {
    digitalWrite(leds, HIGH);
  } else {
    digitalWrite(leds, LOW);
  }
  
  // Stop after 2 seconds
  if (currentTime - blinkStartTime > 2000) {
    blinkSequenceActive = false;
    digitalWrite(leds, LOW);
  }
}

void handleTerrorSequence() {
  if (!terrorSequenceActive) return;
  
  unsigned long currentTime = millis();
  unsigned long elapsed = currentTime - sequenceStartTime;
  
  // Run terror sequence for 5 seconds
  if (elapsed > 5000) {
    terrorSequenceActive = false;
    digitalWrite(leds, LOW);
    // Return servos to center position
    ServoX.write(90);
    ServoY.write(90);
    return;
  }
  
  // Erratic servo movements
  float time = elapsed / 100.0; // Convert to deciseconds for calculations
  
  // Create chaotic movements using sine waves with different frequencies
  int servoXPos = 90 + 40 * sin(time * 0.7) * sin(time * 0.3);
  int servoYPos = 90 + 40 * cos(time * 0.5) * sin(time * 0.9);
  
  // Constrain to safe servo range
  servoXPos = constrain(servoXPos, 40, 140);
  servoYPos = constrain(servoYPos, 40, 140);
  
  ServoX.write(servoXPos);
  ServoY.write(servoYPos);
  
  // Rapid LED flashing (every 150ms)
  if ((elapsed % 150) < 75) {
    digitalWrite(leds, HIGH);
  } else {
    digitalWrite(leds, LOW);
  }
}