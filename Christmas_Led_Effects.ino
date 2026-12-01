
int leds[] = {3, 5, 6, 9, 11};

int fadeButton = 2;
int blinkButton = 4;

int mode = 0;
// 0 = OFF
// 1 = FADE
// 2 = BLINK

int brightness = 0;

void setup() {
  pinMode(fadeButton, INPUT_PULLUP);
  pinMode(blinkButton, INPUT_PULLUP);

  for (int i = 0; i < 5; i++) {
    pinMode(leds[i], OUTPUT);
  }
}

void loop() {
  readButtons();

  if (mode == 1) {
    fadeEffect();
  }
  else if (mode == 2) {
    blinkEffect();
  }
  else {
    turnOffLeds();
  }
}

// ===== BUTTONS =====

void readButtons() {
  if (digitalRead(fadeButton) == LOW) {
    mode = 1;
    delay(200); // Debounce
  }
  if (digitalRead(blinkButton) == LOW) {
    mode = 2;
    delay(200); // Debounce
  }
}

// ===== EFFECTS =====

void fadeEffect() {
  // Fade in
  for (brightness = 0; brightness <= 255; brightness+=3) {
    if (checkModeChange()) return;
    writeAll(brightness);
    delay(40);
  }

  // Fade out
  for (brightness = 255; brightness >= 0; brightness-=3) {
    if (checkModeChange()) return;
    writeAll(brightness);
    delay(40);
  }

  // KEEP THE LEDS OFF
  writeAll(0);      // Ensure all LEDs are OFF
  delay(1500);      // Keep LEDs off for 1.5 seconds
}

void blinkEffect() {
  if (checkModeChange()) return;
  turnOnLeds();
  waitWithCheck(700);

  if (checkModeChange()) return;
  turnOffLeds();
  waitWithCheck(700);
}

// ===== HELPERS =====

bool checkModeChange() {
  if (digitalRead(fadeButton) == LOW) {
    mode = 1;
    delay(200);
    return true;
  }
  if (digitalRead(blinkButton) == LOW) {
    mode = 2;
    delay(200);
    return true;
  }
  return false;
}

void waitWithCheck(int timeMs) {
  for (int t = 0; t < timeMs / 10; t++) {
    if (checkModeChange()) return;
    delay(10);
  }
}

void writeAll(int value) {
  for (int i = 0; i < 5; i++) {
    analogWrite(leds[i], value);
  }
}

void turnOnLeds() {
  for (int i = 0; i < 5; i++) {
    digitalWrite(leds[i], HIGH);
  }
}

void turnOffLeds() {
  for (int i = 0; i < 5; i++) {
    digitalWrite(leds[i], LOW);
  }
}
