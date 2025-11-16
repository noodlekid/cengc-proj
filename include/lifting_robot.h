/**
 * @file lifting_robot.h
 * @brief Robot that moves by lifting itself with motor rotations
 */

#ifndef LIFTING_ROBOT_H
#define LIFTING_ROBOT_H

#include <Arduino.h>
#include "motor_control.h"

class LiftingRobot {
public:
    /**
     * @brief Constructor
     * @param leftMotorPort Left motor port
     * @param rightMotorPort Right motor port
     * @param liftDuration Duration of one lift cycle (ms) - calibrated to 400ms
     */
    LiftingRobot(uint8_t leftMotorPort, uint8_t rightMotorPort, 
                 uint16_t liftDuration = 400);
    
    void begin();
    
    /**
     * @brief Move forward - both motors rotate once
     */
    void moveForward(uint8_t lifts = 1, uint8_t speed = 200);
    
    /**
     * @brief Turn left - right motor rotates once
     */
    void turnLeft(uint8_t lifts = 1, uint8_t speed = 200);
    
    /**
     * @brief Turn right - left motor rotates once
     */
    void turnRight(uint8_t lifts = 1, uint8_t speed = 200);
    
    /**
     * @brief Set lift duration
     */
    void setLiftDuration(uint16_t durationMs);
    
    MotorController& getLeftMotor() { return leftMotor_; }
    MotorController& getRightMotor() { return rightMotor_; }

private:
    MotorController leftMotor_;
    MotorController rightMotor_;
    uint16_t liftDuration_;
    
    void liftMotor(MotorController& motor, uint8_t speed);
};

#endif
