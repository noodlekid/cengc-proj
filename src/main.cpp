/**
 * @file rover_sweep_tracking.ino
 * @brief Stationary rover using DC motor sweep to find and track line
 * 
 * Hardware:
 * - KY-033 on A5
 * - M3: Sweep motor (rotates sensor)
 * - M1, M2: Drive motors (rotate rover base)
 * 
 * Behavior:
 * 1. Sweep sensor to find line
 * 2. Calculate which way to turn
 * 3. Rotate rover to face line
 */

#include "motor_control.h"
#include "line_detector.h"
#include "sweep_sensor.h"
#include <stdint.h>


void alignToLine(uint8_t);
DifferentialDrive rover(1, 2);
MotorController sweepMotor(3);

LineDetector sensor(A5, 255);
SweepSensor sweepSensor(&sensor, &sweepMotor, 2000); 

void setup() {
    Serial.begin(9600);
    Serial.println("Rover Sweep Tracking");
    
    rover.begin();
    sweepSensor.begin();
    
    delay(1000);
}

void loop() {
    int16_t position = sweepSensor.sweepLeftToRight(100);
    
    if (position < 0) {
        position = sweepSensor.sweepRightToLeft(100);
    }
    
    if (position < 0) {
        Serial.println("No line - staying still");
        rover.stop();
        delay(2000);
        return;
    }
    
    Serial.print("Line at ");
    Serial.print(position);
    Serial.println("%");
    
    alignToLine(position);
    
    delay(1000);
}

/**
 * @brief Rotate rover to align with detected line
 */
void alignToLine(uint8_t position) {
    int8_t relative = sweepSensor.getRelativePosition();
    
    Serial.print("Offset: ");
    Serial.println(relative);
    
    if (abs(relative) < 15) {
        Serial.println("Already aligned!");
        rover.stop();
        return;
    }
    
    if (relative > 0) {
        Serial.println("Turn RIGHT");
        rover.spinRight(100);
    } else {
        Serial.println("Turn LEFT");
        rover.spinLeft(100);
    }
    
    uint16_t turnTime = map(abs(relative), 0, 100, 100, 1500);
    delay(turnTime);
    
    rover.stop();
}

/**
 * @brief Continuous tracking mode
 */
void continuousMode() {
    // Continuously sweep back and forth
    if (sweepSensor.continuousSweep(255)) {
        // Line found
        uint8_t pos = sweepSensor.getLinePosition();
        Serial.print("Line tracking at ");
        Serial.print(pos);
        Serial.println("%");
        
        // Could update rover orientation here
    }
}
