#include <Servo.h>
#include <SoftwareSerial.h>
SoftwareSerial vc02(2, 3);

// ================= SERVOS =================
Servo tyreServo;
Servo handleServo;
Servo flipServo;
Servo leftHolderServo;
Servo rightHolderServo;

// ================= PINS =================
const int TYRE_SERVO_PIN   = 9;
const int HANDLE_SERVO_PIN = 10;
const int FLIP_SERVO_PIN   = 6;
const int LEFT_HOLDER_PIN  = 8;
const int RIGHT_HOLDER_PIN = 7;

// ================= HANDLE POSITIONS =================
const int HANDLE_HOME  = 90;
const int HANDLE_RIGHT = 5;
const int HANDLE_LEFT  = 160;

// ================= TYRE POSITIONS =================
const int TYRE_HOME_RIGHT = 160;
const int TYRE_PICK_RIGHT = 80;

const int TYRE_HOME_LEFT  = 20;
const int TYRE_PICK_LEFT  = 100;

// ================= FLIP POSITIONS =================
const int FLIP_HOME_RIGHT = 0;
const int FLIP_HOME_LEFT  = 180;

// ================= HOLDER POSITIONS =================
const int RIGHT_HOLDER_DOWN = 120;
const int RIGHT_HOLDER_UP   = 0;
const int LEFT_HOLDER_DOWN  = 0;
const int LEFT_HOLDER_UP    = 120;

// ================= TIMING =================
const int TYRE_STEP_DELAY    = 4;
const int HANDLE_STEP_DELAY  = 10;
const int FLIP_STEP_DELAY    = 2;
const int HOLDER_STEP_DELAY  = 10;

const int GRIP_DELAY         = 250;
const int FLIP_SETTLE_DELAY  = 450;
const int HOLDER_SETTLE      = 200;
const int ALIGN_DELAY        = 120;
const int BETWEEN_PAGE_DELAY = 600;

bool currentSideRight = true;
int handlePos = HANDLE_HOME;

// ================= SMOOTH MOVE =================
void smoothMove(Servo &s, int fromA, int toA, int delayVal)
{
  int step = (fromA < toA) ? 1 : -1;

  for (int a = fromA; a != toA; a += step)
  {
    s.write(a);
    delay(delayVal);
  }

  s.write(toA);
}

void moveHandleTo(int target)
{
  smoothMove(handleServo, handlePos, target, HANDLE_STEP_DELAY);
  handlePos = target;
}

void moveFlip(int a, int b) { smoothMove(flipServo, a, b, FLIP_STEP_DELAY); }
void moveTyre(int a, int b) { smoothMove(tyreServo, a, b, TYRE_STEP_DELAY); }

void moveLeftHolder(int a, int b) {
  smoothMove(leftHolderServo, a, b, HOLDER_STEP_DELAY);
}
void moveRightHolder(int a, int b) {
  smoothMove(rightHolderServo, a, b, HOLDER_STEP_DELAY);
}

// =====================================================
// SYSTEM INITIALIZE
// =====================================================
void initializeSystem()
{
  // holders UP initially
  leftHolderServo.write(LEFT_HOLDER_UP);
  rightHolderServo.write(RIGHT_HOLDER_UP);

  delay(500);
}

// =====================================================
// SIDE SELECTION
// =====================================================
void selectRight()
{
  currentSideRight = true;

  moveFlip(flipServo.read(), FLIP_HOME_RIGHT);
  moveTyre(tyreServo.read(), TYRE_HOME_RIGHT);

  delay(ALIGN_DELAY);

  moveHandleTo(HANDLE_RIGHT);
}

void selectLeft()
{
  currentSideRight = false;

  moveFlip(flipServo.read(), FLIP_HOME_LEFT);
  moveTyre(tyreServo.read(), TYRE_HOME_LEFT);

  delay(ALIGN_DELAY);

  moveHandleTo(HANDLE_LEFT);
}

// =====================================================
// PAGE TURN ENGINE
// =====================================================
void turnPage()
{
  bool rightTurn = currentSideRight;

  int TYRE_HOME = rightTurn ? TYRE_HOME_RIGHT : TYRE_HOME_LEFT;
  int TYRE_PICK = rightTurn ? TYRE_PICK_RIGHT : TYRE_PICK_LEFT;

  int HANDLE_DOWN = rightTurn ? HANDLE_RIGHT : HANDLE_LEFT;
  int HANDLE_UP   = rightTurn ? HANDLE_RIGHT + 45 : HANDLE_LEFT - 45;

  int FLIP_HOME   = rightTurn ? FLIP_HOME_RIGHT : FLIP_HOME_LEFT;
  int FLIP_FULL   = rightTurn ? 180 : 0;

  // STEP 1: Clamp BOTH
  moveRightHolder(rightHolderServo.read(), RIGHT_HOLDER_DOWN);
  moveLeftHolder(leftHolderServo.read(), LEFT_HOLDER_DOWN);

  delay(HOLDER_SETTLE);

  // STEP 2: Release turning side
  if (rightTurn)
    moveRightHolder(RIGHT_HOLDER_DOWN, RIGHT_HOLDER_UP);
  else
    moveLeftHolder(LEFT_HOLDER_DOWN, LEFT_HOLDER_UP);

  delay(150);

  moveHandleTo(HANDLE_DOWN);
  moveTyre(TYRE_HOME, TYRE_PICK);
  delay(GRIP_DELAY);
  moveHandleTo(HANDLE_UP);
  moveFlip(FLIP_HOME, FLIP_FULL);

  if (rightTurn)
    moveLeftHolder(LEFT_HOLDER_DOWN, LEFT_HOLDER_UP);
  else
    moveRightHolder(RIGHT_HOLDER_DOWN, RIGHT_HOLDER_UP);

  delay(2);

  delay(FLIP_SETTLE_DELAY);

  if (rightTurn)
    moveRightHolder(RIGHT_HOLDER_UP, RIGHT_HOLDER_DOWN);
  else
    moveLeftHolder(LEFT_HOLDER_UP, LEFT_HOLDER_DOWN);

  delay(HANDLE_STEP_DELAY);

  if (rightTurn)
    moveLeftHolder(LEFT_HOLDER_UP, LEFT_HOLDER_DOWN);
  else
    moveRightHolder(RIGHT_HOLDER_UP, RIGHT_HOLDER_DOWN);

  delay(HOLDER_SETTLE);

  moveHandleTo(HANDLE_HOME);
  moveTyre(TYRE_PICK, TYRE_HOME);
  moveFlip(FLIP_FULL, FLIP_HOME);
}

// =====================================================
// MULTIPLE PAGE
// =====================================================
void turnMultiplePages(int count)
{
  for (int i = 0; i < count; i++)
  {
    turnPage();
    delay(BETWEEN_PAGE_DELAY);
  }
}

// =====================================================
// SETUP
// =====================================================
void setup()
{
  vc02.begin(9600);

  tyreServo.attach(TYRE_SERVO_PIN);
  handleServo.attach(HANDLE_SERVO_PIN);
  flipServo.attach(FLIP_SERVO_PIN);
  leftHolderServo.attach(LEFT_HOLDER_PIN);
  rightHolderServo.attach(RIGHT_HOLDER_PIN);

  handleServo.write(HANDLE_HOME);
  handlePos = HANDLE_HOME;

  flipServo.write(FLIP_HOME_RIGHT);
  tyreServo.write(TYRE_HOME_RIGHT);

  initializeSystem();
}

// =====================================================
// LOOP
// =====================================================
void loop()
{
  if (vc02.available() >= 2)
  {
    byte b1 = vc02.read();
    byte b2 = vc02.read();

    if (b1 == 0xA1 && b2 == 0x90)
      selectRight();

    else if (b1 == 0xA1 && b2 == 0x91)
      selectLeft();

    else if (b1 == 0xA0 && b2 == 0x90)
      turnPage();

    else if (b1 == 0xA0 && b2 == 0x91)
      turnMultiplePages(5);

    else if (b1 == 0xA0 && b2 == 0x92)
      turnMultiplePages(10);

    else if (b1 == 0xA0 && b2 == 0x95) // Holders Up
    {
      moveLeftHolder(leftHolderServo.read(), LEFT_HOLDER_UP);
      moveRightHolder(rightHolderServo.read(), RIGHT_HOLDER_UP);
    }

    else if (b1 == 0xA0 && b2 == 0x96) // Right Holder Up
    {
      moveRightHolder(rightHolderServo.read(), RIGHT_HOLDER_UP);
    }

    else if (b1 == 0xA0 && b2 == 0x97) // Left Holder Up
    {
      moveLeftHolder(leftHolderServo.read(), LEFT_HOLDER_UP);
    }
  }
}
