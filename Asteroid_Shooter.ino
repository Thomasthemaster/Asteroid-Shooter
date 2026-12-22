/*
Asteroid Shooter
Made by Thomas Hung
Dec 22, 2026
*/
bool wokwi_sim = false; // turn to true if in wokwi simulation

#include <Wire.h>
#include <LedControl.h>
#include <LiquidCrystal_I2C.h>

// MAX7219 Pins: DIN = 11, CLK = 13, CS = 10, 4 devices
LedControl lc = LedControl(11, 13, 10, 4);

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int MPU_ADDR = 0x68; // GY-521 I2C address
const int buttonPin = 2;   // Fire laser button
const int buzzerPin = A1;  // Passive buzzer
const int devPin4 = 4;     // Ground on boot: 3-round burst machine gun (ba-da-ba + 1s pause)
const int devPin5 = 5;     // Ground on boot: Ultra continuous machine gun (no pause)

int16_t accelY;
int shipX = 3; // Center of 3-pixel fighter ship

// Expanded to 20 bullets so Ultra Machine Gun can flood the 32-row screen
const int MAX_BULLETS = 20;
bool bulletActive[MAX_BULLETS];
int bulletX[MAX_BULLETS];
int bulletY[MAX_BULLETS];

// Firing & Cheat Modes: 0 = Normal, 1 = Pin 4 Burst, 2 = Pin 5 Ultra
int cheatMode = 0;
unsigned long lastShotTime = 0;
int burstShotsFired = 0; // Tracks shots inside the 3-round burst

// Two simultaneous meteors
int meteorX[2] = {2, 6};
int meteorY[2] = {0, -15};
bool meteorActive[2] = {true, true};

// 3-Minute (180,000 ms) Survival Timer
unsigned long gameStartTime = 0;
const unsigned long GAME_DURATION = 180000UL; // 3 minutes in milliseconds
bool spawningEnabled = true;

int score = 0;
unsigned long lastMeteorMove = 0;
unsigned long meteorSpeed = 140;

void setup() {
  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.home();
  lcd.print("Score: 0");
  Wire.setWireTimeout(3000, true); // Prevents I2C freezes during fast movement

  // Wake up GY-521 from default sleep mode
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  for (int dev = 0; dev < 4; dev++) {
    lc.shutdown(dev, false);
    lc.setIntensity(dev, 4);
    lc.clearDisplay(dev);
  }

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  pinMode(devPin4, INPUT_PULLUP);
  pinMode(devPin5, INPUT_PULLUP);

  // Check secret cheat pins on boot (Pin 5 overrides Pin 4 if both grounded)
  if (digitalRead(devPin5) == LOW) {
    cheatMode = 2; // Ultra continuous machine gun
  } else if (digitalRead(devPin4) == LOW) {
    cheatMode = 1; // 3-round burst + 1s cooldown
  }

  randomSeed(analogRead(A0));
  resetGame();
}

void loop() {
  readTilt();

  // 1. Check if 3 minutes (180,000 ms) have passed
  if (spawningEnabled && (millis() - gameStartTime >= GAME_DURATION)) {
    spawningEnabled = false;
  }

  // 2. Steer 3-pixel ship
  if (accelY < -3000) shipX++;
  else if (accelY > 3000) shipX--;
  shipX = constrain(shipX, 1, 6);

  // 3. Handle Weapon Firing based on active mode
  handleFiring();

  // 4. Move all active bullets upward
  for (int b = 0; b < MAX_BULLETS; b++) {
    if (bulletActive[b]) {
      bulletY[b] -= 2;
      if (bulletY[b] < 0) {
        bulletActive[b] = false;
      } else {
        checkBulletHits(b);
      }
    }
  }

  // 5. Drop active meteors on timer
  if (millis() - lastMeteorMove > meteorSpeed) {
    lastMeteorMove = millis();

    for (int i = 0; i < 2; i++) {
      if (!meteorActive[i]) continue;

      meteorY[i]++;

      // Check mid-air collisions with any active bullet
      for (int b = 0; b < MAX_BULLETS; b++) {
        if (bulletActive[b]) {
          checkBulletHits(b);
        }
      }

      // Check collision with 3-pixel ship at rows 30-31
      if (meteorActive[i] && meteorY[i] >= 30 && meteorY[i] <= 31) {
        if (abs(meteorX[i] - shipX) <= 1) {
          gameOver();
          return;
        }
      }

      // Meteor safely passed bottom of screen
      if (meteorActive[i] && meteorY[i] > 31) {
        score++;
        updateScore();
        if (spawningEnabled) {
          spawnMeteor(i, random(-6, 1));
        } else {
          meteorActive[i] = false;
        }
      }
    }

    // Win once 3 minutes pass and final asteroids clear
    if (!spawningEnabled && !meteorActive[0] && !meteorActive[1]) {
      gameWin();
      return;
    }
  }

  drawScreen();
  delay(55);
}

void updateScore() {
  lcd.clear();
  lcd.print("Score: ");
  lcd.print(score);
}

void handleFiring() {
  bool buttonPressed = (digitalRead(buttonPin) == LOW);
  unsigned long now = millis();

  if (cheatMode == 2) {
    // PIN 5 ULTRA MACHINE GUN: Continuous spray every 55ms, zero burst pause
    if (buttonPressed && (now - lastShotTime >= 55)) {
      fireBullet();
      lastShotTime = now;
    }
  } 
  else if (cheatMode == 1) {
    // PIN 4 BURST MACHINE GUN: "ba-da-ba" (3 shots, 75ms apart), then 1000ms pause
    if (burstShotsFired > 0 && burstShotsFired < 3) {
      // Finish the 3-round burst automatically
      if (now - lastShotTime >= 75) {
        fireBullet();
        lastShotTime = now;
        burstShotsFired++;
      }
    } else if (buttonPressed && (now - lastShotTime >= 1000)) {
      // Start a new 3-round burst after the 1-second pause
      fireBullet();
      lastShotTime = now;
      burstShotsFired = 1;
    }
  } 
  else {
    // NORMAL MODE: 1 shot per 1000ms
    if (buttonPressed && (now - lastShotTime >= 1000)) {
      fireBullet();
      lastShotTime = now;
    }
  }
}

void fireBullet() {
  for (int b = 0; b < MAX_BULLETS; b++) {
    if (!bulletActive[b]) {
      bulletActive[b] = true;
      bulletX[b] = shipX;
      bulletY[b] = 29;
      int pitch = (cheatMode == 2) ? 2000 : (cheatMode == 1 ? 1750 : 1400);
      tone(buzzerPin, pitch, 18);
      break;
    }
  }
}

void checkBulletHits(int b) {
  if (!bulletActive[b]) return;

  for (int i = 0; i < 2; i++) {
    if (meteorActive[i] && meteorY[i] >= 0 && bulletX[b] == meteorX[i] && bulletY[b] <= meteorY[i]) {
      bulletActive[b] = false;
      score += 2;
      updateScore();
      tone(buzzerPin, 650, 35);

      if (spawningEnabled) {
        spawnMeteor(i, random(-8, 0));
      } else {
        meteorActive[i] = false;
      }
      break;
    }
  }
}

void readTilt() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 4, true);

  if (Wire.available() >= 4) {
    int16_t rawX = Wire.read() << 8 | Wire.read();
    accelY = Wire.read() << 8 | Wire.read();
  }
}

void spawnMeteor(int index, int startY) {
  meteorActive[index] = true;
  meteorY[index] = startY;
  meteorX[index] = random(1, 7);

  long nextSpeed = 140L - ((long)score * 2L);
  if (nextSpeed < 45L) nextSpeed = 45L;
  meteorSpeed = (unsigned long)nextSpeed;
}

void drawScreen() {
  for (int dev = 0; dev < 4; dev++) {
    lc.clearDisplay(dev);
  }

  // Draw 3-pixel fighter ship (_▲_)
  drawPixel(shipX, 30, true);
  drawPixel(shipX - 1, 31, true);
  drawPixel(shipX, 31, true);
  drawPixel(shipX + 1, 31, true);

  // Draw all active bullets
  for (int b = 0; b < MAX_BULLETS; b++) {
    if (bulletActive[b]) {
      drawPixel(bulletX[b], bulletY[b], true);
    }
  }

  // Draw active meteors
  for (int i = 0; i < 2; i++) {
    if (meteorActive[i] && meteorY[i] >= 0 && meteorY[i] <= 31) {
      drawPixel(meteorX[i], meteorY[i], true);
    }
  }
}

void drawPixel(int x, int y, bool state) {
  if (x < 0 || x > 7 || y < 0 || y > 31) return;

  int device = 3 - (y / 8);
  int localRow = y % 8;
  if (wokwi_sim) {
    lc.setLed(device, x, 7-localRow, state); // WOKWI SIMULATION; MAX7219 LED Matrices at the time were oriented wrong in Wokwi to match FC-16. 
  }
  else {
    lc.setLed(device, x, localRow, state); // normal code line
  }
}

void resetGame() {
  score = 0;
  updateScore();
  meteorSpeed = 140;
  spawningEnabled = true;
  gameStartTime = millis();
  lastShotTime = 0;
  burstShotsFired = 0;

  for (int b = 0; b < MAX_BULLETS; b++) {
    bulletActive[b] = false;
  }

  spawnMeteor(0, 0);
  spawnMeteor(1, -16);
}

void gameWin() {
  int notes[] = {523, 659, 784, 1047};
  for (int n = 0; n < 4; n++) {
    tone(buzzerPin, notes[n], 150);
    delay(170);
  }
  delay(1500);
  resetGame();
}

void gameOver() {
  tone(buzzerPin, 140, 500);
  for (int flash = 0; flash < 3; flash++) {
    for (int dev = 0; dev < 4; dev++) {
      for (int r = 0; r < 8; r++) lc.setRow(dev, r, B11111111);
    }
    delay(400);
    for (int dev = 0; dev < 4; dev++) lc.clearDisplay(dev);
    delay(250);
  }
  resetGame();
}
