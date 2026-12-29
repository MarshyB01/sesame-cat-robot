#include <Arduino.h>
#include <ESP32Servo.h>

// ======================================================================
// --- CONFIGURATION ---
// ======================================================================

Servo servos[8];

// Motor Pin Mapping
// Index: 0  1  2  3  4   5   6   7
const int servoPins[8] = {1, 2, 4, 6, 8, 10, 13, 14};
// Distro board pins: (uncomment if needed)
// const int servoPins[8] = {15, 2, 23, 19, 4, 16, 17, 18};

// Pulse width settings
const int MIN_PULSE = 732;
const int MAX_PULSE = 2929;

// Track current servo angles
int currentAngles[8] = {90, 90, 90, 90, 90, 90, 90, 90};

// ======================================================================
// --- FUNCTION DECLARATIONS ---
// ======================================================================

void moveMotor(int id, int angle);
void moveAll(int angle);
void stopMotors();
void attachAllServos();
void moveLegs();

// ======================================================================
// --- SETUP ---
// ======================================================================

void setup() {
  Serial.begin(115200);
  while (!Serial);

  Serial.println("-----------------------------------");
  Serial.println("   Sesame Motor Tester Interface   ");
  Serial.println("-----------------------------------");
  Serial.println("Commands:");
  Serial.println("1. id,angle   -> e.g. '0,90'");
  Serial.println("2. all,angle  -> e.g. 'all,90'");
  Serial.println("3. legs       -> move servos 4,5,6,7 together");
  Serial.println("4. stop       -> detaches all motors");
  Serial.println("-----------------------------------");

  // Allocate timers for ESP32Servo
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  // Attach all servos and start at 90
  attachAllServos();
  moveAll(90);

  Serial.println("All servos initialized to 90 degrees.");
}

// ======================================================================
// --- MAIN LOOP ---
// ======================================================================

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() == 0) return;

    // ------------------------------
    // stop command
    // ------------------------------
    if (input.equalsIgnoreCase("stop")) {
      stopMotors();
      return;
    }

    // ------------------------------
    // legs command
    // ------------------------------
    if (input.equalsIgnoreCase("legs")) {
      moveLegs();
      return;
    }

    // ------------------------------
    // Parse key,value format
    // ------------------------------
    int commaIndex = input.indexOf(',');

    if (commaIndex != -1) {
      String cmd = input.substring(0, commaIndex);
      String valStr = input.substring(commaIndex + 1);
      int angle = valStr.toInt();

      if (angle < 0) angle = 0;
      if (angle > 180) angle = 180;

      if (cmd.equalsIgnoreCase("all")) {
        moveAll(angle);
      } else {
        int motorId = cmd.toInt();
        if (motorId == 0 && cmd.charAt(0) != '0') {
          Serial.println("Error: Invalid Motor ID");
        } else {
          moveMotor(motorId, angle);
        }
      }
    } else {
      Serial.println("Error: Invalid format. Use 'id,angle', 'all,angle', 'legs', or 'stop'.");
    }
  }
}

// ======================================================================
// --- HELPER FUNCTIONS ---
// ======================================================================

void attachAllServos() {
  for (int i = 0; i < 8; i++) {
    if (!servos[i].attached()) {
      servos[i].setPeriodHertz(50);
      servos[i].attach(servoPins[i], MIN_PULSE, MAX_PULSE);
    }
  }
}

void moveMotor(int id, int angle) {
  if (id < 0 || id > 7) {
    Serial.println("Error: Motor ID must be 0-7");
    return;
  }

  if (!servos[id].attached()) {
    servos[id].setPeriodHertz(50);
    servos[id].attach(servoPins[id], MIN_PULSE, MAX_PULSE);
  }

  servos[id].write(angle);
  currentAngles[id] = angle;

  Serial.print("OK: Motor ");
  Serial.print(id);
  Serial.print(" -> ");
  Serial.println(angle);
}

void moveAll(int angle) {
  Serial.print("Moving ALL to ");
  Serial.println(angle);

  for (int i = 0; i < 8; i++) {
    if (!servos[i].attached()) {
      servos[i].setPeriodHertz(50);
      servos[i].attach(servoPins[i], MIN_PULSE, MAX_PULSE);
    }

    servos[i].write(angle);
    currentAngles[i] = angle;
  }
}

void moveLegs() {
  Serial.println("Moving servos 4, 5, 6, 7 together...");

  // Reattach in case they were stopped before
  for (int i = 4; i <= 7; i++) {
    if (!servos[i].attached()) {
      servos[i].setPeriodHertz(50);
      servos[i].attach(servoPins[i], MIN_PULSE, MAX_PULSE);
    }
  }

  int target4 = 0;
  int target5 = 180;
  int target6 = 0;
  int target7 = 180;

  int pos4 = currentAngles[4];
  int pos5 = currentAngles[5];
  int pos6 = currentAngles[6];
  int pos7 = currentAngles[7];

  while (pos4 != target4 || pos5 != target5 || pos6 != target6 || pos7 != target7) {
    if (pos4 > target4) pos4--;
    if (pos5 < target5) pos5++;
    if (pos6 > target6) pos6--;
    if (pos7 < target7) pos7++;

    servos[4].write(pos4);
    servos[5].write(pos5);
    servos[6].write(pos6);
    servos[7].write(pos7);

    currentAngles[4] = pos4;
    currentAngles[5] = pos5;
    currentAngles[6] = pos6;
    currentAngles[7] = pos7;

    delay(15);
  }

  Serial.println("Leg movement complete.");
}legs

void stopMotors() {
  Serial.println("Stopping (detaching) all motors...");
  for (int i = 0; i < 8; i++) {
    if (servos[i].attached()) {
      servos[i].detach();
    }
  }
  Serial.println("Motors are now OFF.");
}