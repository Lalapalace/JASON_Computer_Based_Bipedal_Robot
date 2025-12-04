// ESP32 BiPed with Bluetooth Classic (SPP) command control
// Commands accepted via USB Serial or Bluetooth SPP:
//   "walk"  -> start walking
//   "stop"  -> stop and center
//   "reset" -> hard reset servos to 90 degrees
//   "left"  -> turn left
//   "right" -> turn right
//   "dance" -> LegFlap Dance
//   "dance2" - Triangle Height Dance

#include <ESP32Servo.h>
#include <ESP32PWM.h>
#include "BluetoothSerial.h"

// --- Bluetooth Serial ---
BluetoothSerial SerialBT;

// --- Servo pins for ESP32 (GPIO numbers) ---
byte LeftHipPin    = 14;
byte LeftAnklePin  = 27;
byte RightHipPin   = 26;
byte RightAnklePin = 25;

// --- Servo objects ---
Servo LeftHip, RightHip, LeftAnkle, RightAnkle;

// --- Limits and state variables ---
byte LeftHipCenterLimit, LeftHipInLimit, LeftHipOutLimit, LeftHipCurrent;
float LeftHipInc;

byte RightHipCenterLimit, RightHipInLimit, RightHipOutLimit, RightHipCurrent;
float RightHipInc;

byte LeftAnkleCenterLimit, LeftAnkleLeftLimit, LeftAnkleRightLimit, LeftAnkleCurrent;
float LeftAnkleInc;

byte RightAnkleCenterLimit, RightAnkleLeftLimit, RightAnkleRightLimit, RightAnkleCurrent;
float RightAnkleInc;

// --- Walking modes ---
byte WalkMode        = 0;
byte WalkModeStop    = 0;
byte WalkModeForward = 1;
byte WalkModeLeft    = 2;
byte WalkModeRight   = 3;
byte WalkModeDance   = 4;   // Dance 1
byte WalkModeDance2  = 5;   // Dance 2 (Height Triangle Dance)

// --- Timers / speed controls ---
long WalkTimer;
int  WalkDelay = 140;    
long SubStepTimer;
int  SubSteps;
int  LoopDelay = 20;

String serialCommand = "";

// =========================================================
void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("ESP32 BiPed Starting...");

  SerialBT.begin("ESP32_Biped");
  Serial.println("Bluetooth SPP started. Pair with: ESP32_Biped");

  randomSeed(analogRead(34));

  SubSteps = 5;          
  NormalWalk();

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  LeftHip.setPeriodHertz(50);   LeftHip.attach(LeftHipPin, 500, 2400);
  LeftAnkle.setPeriodHertz(50); LeftAnkle.attach(LeftAnklePin, 500, 2400);
  RightHip.setPeriodHertz(50);  RightHip.attach(RightHipPin, 500, 2400);
  RightAnkle.setPeriodHertz(50);RightAnkle.attach(RightAnklePin, 500, 2400);

  NormalWalk();
  LegsInit();
  WalkStop();
  delay(1500);
  HipsCenterPosition();

  WalkTimer = millis();

  Serial.println("Commands: walk, stop, reset, left, right, dance, dance2");
  SerialBT.println("Commands: walk, stop, reset, left, right, dance, dance2");
}

// =========================================================
void loop() {
  if (SerialBT.available()) {
    serialCommand = SerialBT.readStringUntil('\n');
    serialCommand.trim();
    handleCommand(serialCommand, true);
  } else if (Serial.available()) {
    serialCommand = Serial.readStringUntil('\n');
    serialCommand.trim();
    handleCommand(serialCommand, false);
  }

  if (WalkMode == WalkModeForward) WalkForward();
  else if (WalkMode == WalkModeLeft) WalkLeft();
  else if (WalkMode == WalkModeRight) WalkRight();
  else if (WalkMode == WalkModeDance) DanceRoutine();
  else if (WalkMode == WalkModeDance2) HeightDanceRoutine();

  delay(LoopDelay);
}

// =========================================================
void handleCommand(String cmd, bool fromBT) {
  if (cmd.length() == 0) return;

  if (cmd.equalsIgnoreCase("walk")) {
    WalkMode = WalkModeForward;
    Serial.println("Walking...");
    if (fromBT) SerialBT.println("Walking...");
  }
  else if (cmd.equalsIgnoreCase("left")) {
    WalkMode = WalkModeLeft;
    Serial.println("Turning LEFT...");
    if (fromBT) SerialBT.println("Turning LEFT...");
  }
  else if (cmd.equalsIgnoreCase("right")) {
    WalkMode = WalkModeRight;
    Serial.println("Turning RIGHT...");
    if (fromBT) SerialBT.println("Turning RIGHT...");
  }
  else if (cmd.equalsIgnoreCase("stop")) {
    WalkStop();
    WalkMode = WalkModeStop;
    Serial.println("Stopped.");
    if (fromBT) SerialBT.println("Stopped.");
  }
  else if (cmd.equalsIgnoreCase("reset")) {
    HardResetTo90();
    WalkMode = WalkModeStop;
    Serial.println("Servos reset to 90.");
    if (fromBT) SerialBT.println("Servos reset to 90.");
  }
  else if (cmd.equalsIgnoreCase("dance")) {
    WalkMode = WalkModeDance;
    Serial.println("Dance 1!");
    if (fromBT) SerialBT.println("Dance 1!");
  }
  else if (cmd.equalsIgnoreCase("dance2")) {
    WalkMode = WalkModeDance2;
    Serial.println("Dance 2!");
    if (fromBT) SerialBT.println("Dance 2!");
  }
  else {
    Serial.println("Unknown command.");
    if (fromBT) SerialBT.println("Unknown command.");
  }
}

// =========================================================
// DANCE 1 – FOOT FLAP (your original)
void DanceRoutine() {

  int danceCycles = 3;
  int upDelay = 300;
  int downDelay = 300;

  int leftTilt = LeftAnkleRightLimit;
  int rightTilt = RightAnkleLeftLimit;

  HardResetTo90();
  delay(400);

  for (int i = 0; i < danceCycles; i++) {

    if (WalkMode != WalkModeDance) break;

    LeftAnklePosition(leftTilt);
    RightAnklePosition(rightTilt);
    delay(upDelay);

    if (WalkMode != WalkModeDance) break;

    LeftAnklePosition(LeftAnkleCenterLimit);
    RightAnklePosition(RightAnkleCenterLimit);
    delay(downDelay);
  }

  HardResetTo90();
  WalkMode = WalkModeStop;
}

// =========================================================
// DANCE 2 – HEIGHT TRIANGLE (NEW)
void HeightDanceRoutine() {

  int cycles = 3;
  int liftDelay = 300;
  int returnDelay = 300;

  int hipTiltLeft  = LeftHipInLimit;     
  int hipTiltRight = RightHipInLimit;    

  int ankleTiltLeft  = LeftAnkleRightLimit;   
  int ankleTiltRight = RightAnkleLeftLimit;   

  HardResetTo90();
  delay(400);

  for (int i = 0; i < cycles; i++) {

    if (WalkMode != WalkModeDance2) break;

    LeftHipPosition(hipTiltLeft);
    RightHipPosition(hipTiltRight);

    LeftAnklePosition(ankleTiltLeft);
    RightAnklePosition(ankleTiltRight);

    delay(liftDelay);

    if (WalkMode != WalkModeDance2) break;

    LeftHipPosition(LeftHipCenterLimit);
    RightHipPosition(RightHipCenterLimit);
    LeftAnklePosition(LeftAnkleCenterLimit);
    RightAnklePosition(RightAnkleCenterLimit);

    delay(returnDelay);
  }

  HardResetTo90();
  WalkMode = WalkModeStop;
}

// =========================================================
int WalkStep(long CurWalkTimer, long CurWalkDelay, long Maxstep) {
  int result = ((millis() - CurWalkTimer) / CurWalkDelay);
  if (result > Maxstep) {
    result = 0;
    WalkTimer = millis();
  }
  return result;
}

// =========================================================
void WalkForward() {
  if (WalkMode != WalkModeForward) WalkTimer = millis();
  int CurStep = WalkStep(WalkTimer, WalkDelay, 8);

  switch (CurStep) {
    case 0: SubStepTimer = millis(); LeftAnkleLeft(); RightAnkleLeft(); break;
    case 1: SubStepTimer = millis(); RightAnkleCenter(); LeftHipCenter(); RightHipCenter(); break;
    case 2: SubStepTimer = millis(); LeftHipIn(); RightHipOut(); break;
    case 3: SubStepTimer = millis(); LeftAnkleCenter(); break;
    case 4: SubStepTimer = millis(); RightAnkleRight(); LeftAnkleRight(); break;
    case 5: SubStepTimer = millis(); LeftAnkleCenter(); LeftHipCenter(); RightHipCenter(); break;
    case 6: SubStepTimer = millis(); RightHipIn(); LeftHipOut(); break;
    case 7: SubStepTimer = millis(); RightAnkleCenter(); break;
  }
}

// =========================================================
void WalkLeft() {
  if (WalkMode != WalkModeLeft) WalkTimer = millis();
  int CurStep = WalkStep(WalkTimer, WalkDelay, 8);

  switch (CurStep) {
    case 0: SubStepTimer = millis(); LeftAnkleLeft(); RightAnkleRight(); break; 
    case 1: SubStepTimer = millis(); LeftHipOut(); RightHipIn(); RightAnkleCenter(); break;
    case 2: SubStepTimer = millis(); LeftHipOut(); RightHipIn(); break;
    case 3: SubStepTimer = millis(); LeftAnkleCenter(); break;
    case 4: SubStepTimer = millis(); RightAnkleLeft(); LeftAnkleRight(); break;
    case 5: SubStepTimer = millis(); LeftHipOut(); RightHipIn(); LeftAnkleCenter(); break;
    case 6: SubStepTimer = millis(); LeftHipCenter(); RightHipCenter(); break;   
    case 7: SubStepTimer = millis(); LeftAnkleCenter(); break;
  }
}

// =========================================================
void WalkRight() {
  if (WalkMode != WalkModeRight) WalkTimer = millis();
  int CurStep = WalkStep(WalkTimer, WalkDelay, 8);

  switch (CurStep) {
    case 0: SubStepTimer = millis(); LeftAnkleRight(); RightAnkleCenter(); break; 
    case 1: SubStepTimer = millis(); LeftHipIn(); RightHipOut(); break;
    case 2: SubStepTimer = millis(); LeftHipIn(); RightHipOut(); RightAnkleCenter(); break;
    case 3: SubStepTimer = millis(); LeftAnkleCenter(); break;
    case 4: SubStepTimer = millis(); RightAnkleLeft(); LeftAnkleCenter(); break;
    case 5: SubStepTimer = millis(); LeftHipCenter(); RightHipCenter(); break;   
    case 6: SubStepTimer = millis(); LeftHipCenter(); RightHipCenter(); break;
    case 7: SubStepTimer = millis(); RightAnkleCenter(); break;
  }
}

// =========================================================
void LegsInit() {
  LeftHipCurrent = LeftHipCenterLimit;
  RightHipCurrent = RightHipCenterLimit;
  LeftAnkleCurrent = LeftAnkleCenterLimit;
  RightAnkleCurrent = RightAnkleCenterLimit;

  LeftAnklePosition(LeftAnkleCurrent);
  RightAnklePosition(RightAnkleCurrent);
  LeftHipPosition(LeftHipCurrent);
  RightHipPosition(RightHipCurrent);
}

void WalkStop() {
  WalkMode = WalkModeStop;
  LeftHipCenter();
  RightHipCenter();
  LeftAnkleCenter();
  RightAnkleCenter();
}

void HardResetTo90() {
  LeftHipPosition(90);
  RightHipPosition(90);
  LeftAnklePosition(90);
  RightAnklePosition(90);
}

// =========================================================
void MoveLeftHip(byte p) {
  if (millis() - SubStepTimer < LoopDelay)
    LeftHipInc = (p - LeftHipCurrent) / (SubSteps);
  LeftHipCurrent += LeftHipInc;
  LeftHip.write(LeftHipCurrent);
}

void MoveRightHip(byte p) {
  if (millis() - SubStepTimer < LoopDelay)
    RightHipInc = (p - RightHipCurrent) / (SubSteps);
  RightHipCurrent += RightHipInc;
  RightHip.write(RightHipCurrent);
}

void MoveLeftAnkle(byte p) {
  if (millis() - SubStepTimer < LoopDelay)
    LeftAnkleInc = (p - LeftAnkleCurrent) / (SubSteps);
  LeftAnkleCurrent += LeftAnkleInc;
  LeftAnkle.write(LeftAnkleCurrent);
}

void MoveRightAnkle(byte p) {
  if (millis() - SubStepTimer < LoopDelay)
    RightAnkleInc = (p - RightAnkleCurrent) / SubSteps;
  RightAnkleCurrent += RightAnkleInc;
  RightAnkle.write(RightAnkleCurrent);
}

// =========================================================
void RightHipIn()      { MoveRightHip(RightHipInLimit); }
void RightHipCenter()  { MoveRightHip(RightHipCenterLimit); }
void RightHipOut()     { MoveRightHip(RightHipOutLimit); }

void LeftHipIn()       { MoveLeftHip(LeftHipInLimit); }
void LeftHipCenter()   { MoveLeftHip(LeftHipCenterLimit); }
void LeftHipOut()      { MoveLeftHip(LeftHipOutLimit); }

void LeftAnkleLeft()   { MoveLeftAnkle(LeftAnkleLeftLimit); }
void LeftAnkleCenter() { MoveLeftAnkle(LeftAnkleCenterLimit); }
void LeftAnkleRight()  { MoveLeftAnkle(LeftAnkleRightLimit); }

void RightAnkleLeft()  { MoveRightAnkle(RightAnkleLeftLimit); }
void RightAnkleCenter(){ MoveRightAnkle(RightAnkleCenterLimit); }
void RightAnkleRight() { MoveRightAnkle(RightAnkleRightLimit); }

// =========================================================
void LeftAnklePosition(byte v){ LeftAnkleCurrent=v; LeftAnkle.write(v); }
void RightAnklePosition(byte v){ RightAnkleCurrent=v; RightAnkle.write(v); }
void LeftHipPosition(byte v){ LeftHipCurrent=v; LeftHip.write(v); }
void RightHipPosition(byte v){ RightHipCurrent=v; RightHip.write(v); }

// =========================================================
void HipsCenterPosition() { LeftHipPosition(LeftHipCenterLimit); RightHipPosition(RightHipCenterLimit); }
void AnklesCenterPosition(){ LeftAnklePosition(LeftAnkleCenterLimit); RightAnklePosition(RightAnkleCenterLimit); }

// =========================================================
void NormalWalk() {
  LeftHipCenterLimit  = 90; LeftHipInLimit  = 50; LeftHipOutLimit = 130;  
  RightHipCenterLimit = 90; RightHipInLimit = 130; RightHipOutLimit = 50;  
  LeftAnkleCenterLimit  = 90; LeftAnkleLeftLimit = 115; LeftAnkleRightLimit = 65;  
  RightAnkleCenterLimit = 90; RightAnkleLeftLimit = 115; RightAnkleRightLimit = 65; 
}

