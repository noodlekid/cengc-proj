/**
 * @file lifting_robot.cpp
 * @brief Implementation of lifting robot controller
 */

#include "lifting_robot.h"

LiftingRobot::LiftingRobot(uint8_t leftMotorPort, uint8_t rightMotorPort,
                           uint16_t liftDuration)
    : leftMotor_(leftMotorPort)
    , rightMotor_(rightMotorPort)
    , liftDuration_(liftDuration)
{
}

void LiftingRobot::begin() {
    leftMotor_.begin();
    rightMotor_.begin();
}

void LiftingRobot::liftMotor(MotorController& motor, uint8_t speed) {
    motor.drive(FORWARD, speed);
    delay(liftDuration_);
    motor.stop();
    delay(100);  // Settle time
}

void LiftingRobot::moveForward(uint8_t lifts, uint8_t speed) {
    for (uint8_t i = 0; i < lifts; i++) {
        // Both motors rotate together
        leftMotor_.drive(FORWARD, speed);
        rightMotor_.drive(FORWARD, speed);
        delay(liftDuration_);
        leftMotor_.stop();
        rightMotor_.stop();
        delay(100);
    }
}

void LiftingRobot::turnLeft(uint8_t lifts, uint8_t speed) {
    for (uint8_t i = 0; i < lifts; i++) {
        // Only right motor rotates
        liftMotor(rightMotor_, speed);
    }
}

void LiftingRobot::turnRight(uint8_t lifts, uint8_t speed) {
    for (uint8_t i = 0; i < lifts; i++) {
        // Only left motor rotates
        liftMotor(leftMotor_, speed);
    }
}

void LiftingRobot::setLiftDuration(uint16_t durationMs) {
    liftDuration_ = durationMs;
}
