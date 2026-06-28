#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SH1106G display = Adafruit_SH1106G(128, 64, &Wire, -1);

// Ultrasonic Pins
const int trigPin = 9;
const int echoPin = 10;

long duration;
int distance;

// Hold Variables
unsigned long holdStartTime = 0;

bool holdActive = false;

bool modeChanged = false;

// Mode Variable
int mode = 0;

void setup() {

  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);

  pinMode(echoPin, INPUT);

  display.begin(0x3C, false);

  display.clearDisplay();

  display.display();
}

void loop() {

  // Ultrasonic Trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Read Echo
  duration = pulseIn(echoPin, HIGH);

  distance = duration * 0.034 / 2;

  // ---------------- HOLD MODE SWITCH ----------------

  if(distance > 0 && distance < 5) {

    if(!holdActive) {

      holdStartTime = millis();

      holdActive = true;

      modeChanged = false;
    }

    // Hold for 2 seconds
    if(millis() - holdStartTime > 2000 && !modeChanged) {

      mode++;

      if(mode > 2) {
        mode = 0;
      }

      modeChanged = true;

      delay(500);
    }
  }

  else {

    holdActive = false;
  }

  // ---------------- GESTURE ACTIONS ----------------

  // CLOSE GESTURE
  if(distance >= 3 && distance <= 8) {

    if(mode == 0) {

      Serial.println("MEDIA_VOLUP");
    }

    else if(mode == 1) {

      Serial.println("PPT_NEXT");
    }

    else if(mode == 2) {

      Serial.println("BROWSER_UP");
    }

    delay(700);
  }

  // MID GESTURE
  else if(distance > 11 && distance <= 16) {

    if(mode == 0) {

      Serial.println("MEDIA_VOLDOWN");
    }

    else if(mode == 1) {

      Serial.println("PPT_PREV");
    }

    else if(mode == 2) {

      Serial.println("BROWSER_DOWN");
    }

    delay(700);
  }

  // FAR GESTURE
  else if(distance > 23 && distance <= 30) {

    if(mode == 0) {

      Serial.println("MEDIA_PLAY");
    }

    else if(mode == 1) {

      Serial.println("PPT_START");
    }

    else if(mode == 2) {

      Serial.println("BROWSER_TAB");
    }

    delay(1000);
  }

  // ---------------- OLED DISPLAY ----------------

  display.clearDisplay();

  display.setTextSize(2);

  display.setTextColor(SH110X_WHITE);

  display.setCursor(10, 0);

  display.println("MODE");

  display.setCursor(10, 25);

  if(mode == 0) {

    display.println("MEDIA");
  }

  else if(mode == 1) {

    display.println("PPT");
  }

  else if(mode == 2) {

    display.println("BROWSER");
  }

  // HOLD MESSAGE
  if(holdActive && !modeChanged) {

    display.setTextSize(1);

    display.setCursor(10, 55);

    display.println("HOLD...");
  }

  display.display();

  delay(50);
}