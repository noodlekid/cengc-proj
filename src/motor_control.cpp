/**
 * @file MotorController.cpp
 * @brief Implementation of motor controller classes
 */

#include "motor_control.h"

// ============================================================================
// MotorController Implementation
// ============================================================================

MotorController::MotorController(uint8_t motorPort, uint8_t defaultSpeed)
    : motorPort_(motorPort)
    , currentSpeed_(defaultSpeed)
    , isRunning_(false)
{
    motor_ = new AF_DCMotor(motorPort_);
}

MotorController::~MotorController() {
    if (motor_ != nullptr) {
        motor_->run(RELEASE);
        delete motor_;
        motor_ = nullptr;
    }
}

void MotorController::begin() {
    motor_->setSpeed(currentSpeed_);
    motor_->run(RELEASE);
    isRunning_ = false;
}

void MotorController::forward() {
    motor_->run(FORWARD);
    isRunning_ = true;
}

void MotorController::backward() {
    motor_->run(BACKWARD);
    isRunning_ = true;
}

void MotorController::stop() {
    motor_->run(RELEASE);
    isRunning_ = false;
}

void MotorController::setSpeed(uint8_t speed) {
    currentSpeed_ = constrain(speed, 0, 255);
    motor_->setSpeed(currentSpeed_);
}

uint8_t MotorController::getSpeed() const {
    return currentSpeed_;
}

void MotorController::drive(uint8_t direction, uint8_t speed) {
    setSpeed(speed);
    motor_->run(direction);
    isRunning_ = (direction != RELEASE);
}

void MotorController::rampToSpeed(uint8_t targetSpeed, uint16_t rampTimeMs) {
    const uint8_t steps = 50;
    const uint16_t stepDelay = rampTimeMs / steps;
    const uint8_t startSpeed = currentSpeed_;
    const int16_t speedDelta = targetSpeed - startSpeed;
    
    for (uint8_t i = 0; i <= steps; i++) {
        uint8_t speed = startSpeed + ((speedDelta * i) / steps);
        setSpeed(speed);
        delay(stepDelay);
    }
    
    currentSpeed_ = targetSpeed;
}

bool MotorController::isRunning() const {
    return isRunning_;
}

// ============================================================================
// DifferentialDrive Implementation
// ============================================================================

DifferentialDrive::DifferentialDrive(uint8_t leftMotorPort, uint8_t rightMotorPort)
    : leftMotor_(leftMotorPort)
    , rightMotor_(rightMotorPort)
{
}

DifferentialDrive::~DifferentialDrive() {
    stop();
}

void DifferentialDrive::begin() {
    leftMotor_.begin();
    rightMotor_.begin();
}

void DifferentialDrive::forward(uint8_t speed) {
    leftMotor_.setSpeed(speed);
    rightMotor_.setSpeed(speed);
    leftMotor_.forward();
    rightMotor_.forward();
}

void DifferentialDrive::backward(uint8_t speed) {
    leftMotor_.setSpeed(speed);
    rightMotor_.setSpeed(speed);
    leftMotor_.backward();
    rightMotor_.backward();
}

void DifferentialDrive::turnLeft(uint8_t speed) {
    // Slow left motor, maintain right motor
    leftMotor_.setSpeed(speed / 2);
    rightMotor_.setSpeed(speed);
    leftMotor_.forward();
    rightMotor_.forward();
}

void DifferentialDrive::turnRight(uint8_t speed) {
    // Slow right motor, maintain left motor
    leftMotor_.setSpeed(speed);
    rightMotor_.setSpeed(speed / 2);
    leftMotor_.forward();
    rightMotor_.forward();
}

void DifferentialDrive::spinLeft(uint8_t speed) {
    // Left backward, right forward
    leftMotor_.setSpeed(speed);
    rightMotor_.setSpeed(speed);
    leftMotor_.backward();
    rightMotor_.forward();
}

void DifferentialDrive::spinRight(uint8_t speed) {
    // Left forward, right backward
    leftMotor_.setSpeed(speed);
    rightMotor_.setSpeed(speed);
    leftMotor_.forward();
    rightMotor_.backward();
}

void DifferentialDrive::tankDrive(int16_t leftSpeed, int16_t rightSpeed) {
    // Constrain inputs
    leftSpeed = constrain(leftSpeed, -255, 255);
    rightSpeed = constrain(rightSpeed, -255, 255);
    
    // Left motor
    if (leftSpeed > 0) {
        leftMotor_.drive(FORWARD, leftSpeed);
    } else if (leftSpeed < 0) {
        leftMotor_.drive(BACKWARD, -leftSpeed);
    } else {
        leftMotor_.stop();
    }
    
    // Right motor
    if (rightSpeed > 0) {
        rightMotor_.drive(FORWARD, rightSpeed);
    } else if (rightSpeed < 0) {
        rightMotor_.drive(BACKWARD, -rightSpeed);
    } else {
        rightMotor_.stop();
    }
}

void DifferentialDrive::arcadeDrive(int16_t throttle, int16_t steering) {
    // Constrain inputs
    throttle = constrain(throttle, -255, 255);
    steering = constrain(steering, -255, 255);
    
    // Calculate left and right speeds using arcade mixing
    int16_t leftSpeed = throttle + steering;
    int16_t rightSpeed = throttle - steering;
    
    // Constrain to valid range
    leftSpeed = constrain(leftSpeed, -255, 255);
    rightSpeed = constrain(rightSpeed, -255, 255);
    
    tankDrive(leftSpeed, rightSpeed);
}

void DifferentialDrive::stop() {
    leftMotor_.stop();
    rightMotor_.stop();
}

MotorController& DifferentialDrive::getLeftMotor() {
    return leftMotor_;
}

MotorController& DifferentialDrive::getRightMotor() {
    return rightMotor_;
}