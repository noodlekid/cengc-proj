/**
 * @file main_lifting.cpp
 * @brief Lifting robot using sweep sensor for line tracking
 */

#include "motor_control.h"
#include "line_detector.h"
#include "sweep_sensor.h"
#include "lifting_robot.h"
#include <stdint.h>

void alignToLine(uint8_t);

// Lifting robot with motors on M1 (left) and M2 (right)
LiftingRobot rover(1, 2, 400);  // 400ms = 1 rotation (calibrated)

// Sweep motor on M3
MotorController sweepMotor(3);

// Line sensor on A5
LineDetector sensor(A5, 255);
SweepSensor sweepSensor(&sensor, &sweepMotor, 2000);

void setup() {
    Serial.begin(9600);
    Serial.println("Lifting Rover - Line Tracking");
    
    rover.begin();
    sweepSensor.begin();
    
    delay(1000);
}

void loop() {
    // Sweep to find black line
    Serial.println("Sweeping...");
    int16_t position = sweepSensor.sweepLeftToRight(150);
    
    if (position < 0) {
        position = sweepSensor.sweepRightToLeft(150);
    }
    
    if (position < 0) {
        Serial.println("No line found");
        delay(2000);
        return;
    }
    
    Serial.print("Black line at ");
    Serial.print(position);
    Serial.println("%");
    
    alignToLine(position);
    
    delay(1000);
}

void alignToLine(uint8_t position) {
    int8_t relative = sweepSensor.getRelativePosition();
    
    Serial.print("Offset: ");
    Serial.println(relative);
    
    if (abs(relative) < 15) {
        Serial.println("Aligned - moving forward");
        rover.moveForward(2, 200);
        return;
    }
    
    // Calculate turns needed
    uint8_t turns = map(abs(relative), 0, 100, 1, 4);
    
    if (relative > 0) {
        Serial.print("Turn RIGHT ");
        Serial.print(turns);
        Serial.println("x");
        rover.turnRight(turns, 200);
    } else {
        Serial.print("Turn LEFT ");
        Serial.print(turns);
        Serial.println("x");
        rover.turnLeft(turns, 200);
    }
}