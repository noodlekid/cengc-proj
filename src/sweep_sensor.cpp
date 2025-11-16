/**
 * @file sweep_sensor.cpp
 * @brief Implementation of DC motor-based rotating line sensor
 */

#include "sweep_sensor.h"


SweepSensor::SweepSensor(LineDetector* sensor, MotorController* motor,
                         uint16_t sweepTimeMs)
    : sensor_(sensor)
    , motor_(motor)
    , sweepTimeMs_(sweepTimeMs)
    , currentPosition_(50)
    , linePosition_(-1)
    , lineFound_(false)
    , direction_(FORWARD)
    , sweepStartTime_(0)
    , isSweeping_(false)
{
}

void SweepSensor::begin() {
    sensor_->begin();
    motor_->begin();
    // motor_->stop();
}

int16_t SweepSensor::sweepLeftToRight(uint8_t speed) {
    lineFound_ = false;
    linePosition_ = -1;
    currentPosition_ = 0;
    
    // Start motor moving right
    motor_->drive(FORWARD, speed);
    sweepStartTime_ = millis();
    
    // Sweep across
    while (millis() - sweepStartTime_ < sweepTimeMs_) {
        updatePosition();
        
        if (sensor_->isLineDetected()) {
            lineFound_ = true;
            linePosition_ = currentPosition_;
            motor_->stop();
            return currentPosition_;
        }
        
        delay(20);  // Check every 20ms
    }
    
    motor_->stop();
    currentPosition_ = 100;  // Reached right end
    return -1;
}

int16_t SweepSensor::sweepRightToLeft(uint8_t speed) {
    lineFound_ = false;
    linePosition_ = -1;
    currentPosition_ = 100;
    
    // Start motor moving left
    motor_->drive(BACKWARD, speed);
    sweepStartTime_ = millis();
    
    // Sweep across
    while (millis() - sweepStartTime_ < sweepTimeMs_) {
        updatePosition();
        
        if (sensor_->isLineDetected()) {
            lineFound_ = true;
            linePosition_ = currentPosition_;
            motor_->stop();
            return currentPosition_;
        }
        
        delay(20);
    }
    
    motor_->stop();
    currentPosition_ = 0;  // Reached left end
    return -1;
}

bool SweepSensor::continuousSweep(uint8_t speed) {
    if (!isSweeping_) {
        // Start new sweep
        isSweeping_ = true;
        sweepStartTime_ = millis();
        motor_->drive(direction_, speed);
    }
    
    updatePosition();
    
    // Check for line
    if (sensor_->isLineDetected()) {
        lineFound_ = true;
        linePosition_ = currentPosition_;
        return true;
    }
    
    // Check if reached end
    unsigned long elapsed = millis() - sweepStartTime_;
    if (elapsed >= sweepTimeMs_) {
        // Reverse direction
        motor_->stop();
        delay(100);
        
        direction_ = (direction_ == FORWARD) ? BACKWARD : FORWARD;
        isSweeping_ = false;
        
        // Update position to end point
        if (direction_ == BACKWARD) {
            currentPosition_ = 100;
        } else {
            currentPosition_ = 0;
        }
    }
    
    return false;
}

void SweepSensor::stop() {
    motor_->stop();
    isSweeping_ = false;
}

uint8_t SweepSensor::getCurrentPosition() const {
    return currentPosition_;
}

int16_t SweepSensor::getLinePosition() const {
    return linePosition_;
}

int8_t SweepSensor::getRelativePosition() const {
    if (!lineFound_) {
        return 0;
    }
    
    // Map 0-100 to -100 to +100
    int8_t relative = map(linePosition_, 0, 100, -100, 100);
    return relative;
}

bool SweepSensor::isLineFound() const {
    return lineFound_;
}

void SweepSensor::resetPosition() {
    currentPosition_ = 50;
    linePosition_ = -1;
    lineFound_ = false;
    isSweeping_ = false;
}

void SweepSensor::calibrateSweepTime() {
    Serial.println("Calibrating sweep time...");
    Serial.println("Motor will run until you press a key");
    
    motor_->drive(FORWARD, 150);
    unsigned long startTime = millis();
    
    while (!Serial.available()) {
        delay(10);
    }
    
    motor_->stop();
    sweepTimeMs_ = millis() - startTime;
    
    Serial.print("Sweep time calibrated: ");
    Serial.print(sweepTimeMs_);
    Serial.println(" ms");
    
    // Clear serial buffer
    while (Serial.available()) {
        Serial.read();
    }
}

void SweepSensor::updatePosition() {
    if (!isSweeping_) {
        return;
    }
    
    unsigned long elapsed = millis() - sweepStartTime_;
    uint8_t percentage = (elapsed * 100) / sweepTimeMs_;
    percentage = constrain(percentage, 0, 100);
    
    if (direction_ == FORWARD) {
        // Moving left to right (0 to 100)
        currentPosition_ = percentage;
    } else {
        // Moving right to left (100 to 0)
        currentPosition_ = 100 - percentage;
    }
}
