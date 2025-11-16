/**
 * @file SweepSensor.h
 * @brief Rotating line sensor for stationary robots
 * 
 * Uses DC motor from motor shield to sweep a line sensor
 * to locate line position without moving the robot
 */

#ifndef SWEEP_SENSOR_H
#define SWEEP_SENSOR_H

#include <Arduino.h>
#include "line_detector.h"
#include "motor_control.h"

/**
 * @class SweepSensor
 * @brief Controls a DC motor-mounted line sensor for sweeping search
 */
class SweepSensor {
public:
    /**
     * @brief Constructor
     * @param sensor Pointer to LineDetector
     * @param motor Pointer to MotorController
     * @param sweepTimeMs Time for full left-to-right sweep (milliseconds)
     */
    SweepSensor(LineDetector* sensor, MotorController* motor, 
                uint16_t sweepTimeMs = 2000);
    
    /**
     * @brief Initialize motor and sensor
     */
    void begin();
    
    /**
     * @brief Perform full sweep left to right
     * @param speed Motor speed (0-255)
     * @return Position where line found (0-100), -1 if not found
     */
    int16_t sweepLeftToRight(uint8_t speed = 150);
    
    /**
     * @brief Perform full sweep right to left
     * @param speed Motor speed (0-255)
     * @return Position where line found (0-100), -1 if not found
     */
    int16_t sweepRightToLeft(uint8_t speed = 150);
    
    /**
     * @brief Continuous sweep - call repeatedly in loop
     * Updates position automatically
     * @param speed Motor speed (0-255)
     * @return true if line detected this iteration
     */
    bool continuousSweep(uint8_t speed = 120);
    
    /**
     * @brief Stop sweep motor
     */
    void stop();
    
    /**
     * @brief Get current estimated position (0-100)
     * 0 = full left, 50 = center, 100 = full right
     * @return Current position percentage
     */
    uint8_t getCurrentPosition() const;
    
    /**
     * @brief Get position where line was last found
     * @return Position (0-100), -1 if never found
     */
    int16_t getLinePosition() const;
    
    /**
     * @brief Get relative line position (-100 to +100)
     * @return -100 = far left, 0 = center, +100 = far right
     */
    int8_t getRelativePosition() const;
    
    /**
     * @brief Check if line was found
     * @return true if line detected
     */
    bool isLineFound() const;
    
    /**
     * @brief Reset position tracking
     */
    void resetPosition();
    
    /**
     * @brief Calibrate sweep time
     * Run motor for full sweep and measure time
     */
    void calibrateSweepTime();

private:
    LineDetector* sensor_;
    MotorController* motor_;
    uint16_t sweepTimeMs_;
    
    // Position tracking
    uint8_t currentPosition_;   // 0-100
    int16_t linePosition_;      // -1 if not found
    bool lineFound_;
    
    // Sweep state
    uint8_t direction_;         // FORWARD or BACKWARD
    unsigned long sweepStartTime_;
    bool isSweeping_;
    
    /**
     * @brief Update position based on time and direction
     */
    void updatePosition();
};

#endif // SWEEP_SENSOR_H
