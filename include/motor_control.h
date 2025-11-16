/**
 * @file MotorController.h
 * @brief Motor controller class for DK Electronics Motor Shield (Adafruit v1 clone)
 * @author Mat
 * @date 2024
 */

#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <Arduino.h>
#include <SPI.h>
#include <AFMotor.h>
#include <stdint.h>

/**
 * @class MotorController
 * @brief Controls a single DC motor with speed and direction management
 */
class MotorController {
public:
    /**
     * @brief Constructor
     * @param motorPort Motor port number (1-4 for M1-M4)
     * @param defaultSpeed Default speed value (0-255)
     */
    MotorController(uint8_t motorPort, uint8_t defaultSpeed = 200);
    
    /**
     * @brief Destructor
     */
    ~MotorController();
    
    /**
     * @brief Initialize the motor
     */
    void begin();
    
    /**
     * @brief Drive motor forward at current speed
     */
    void forward();
    
    /**
     * @brief Drive motor backward at current speed
     */
    void backward();
    
    /**
     * @brief Stop motor (coast)
     */
    void stop();
    
    /**
     * @brief Set motor speed
     * @param speed Speed value (0-255)
     */
    void setSpeed(uint8_t speed);
    
    /**
     * @brief Get current speed
     * @return Current speed value
     */
    uint8_t getSpeed() const;
    
    /**
     * @brief Drive motor with specific direction and speed
     * @param direction FORWARD or BACKWARD
     * @param speed Speed value (0-255)
     */
    void drive(uint8_t direction, uint8_t speed);
    
    /**
     * @brief Gradually ramp to target speed
     * @param targetSpeed Target speed (0-255)
     * @param rampTimeMs Ramp time in milliseconds
     */
    void rampToSpeed(uint8_t targetSpeed, uint16_t rampTimeMs);
    
    /**
     * @brief Check if motor is running
     * @return True if motor is active
     */
    bool isRunning() const;

private:
    AF_DCMotor* motor_;
    uint8_t currentSpeed_;
    uint8_t motorPort_;
    bool isRunning_;
};

/**
 * @class DifferentialDrive
 * @brief Differential drive controller for robot/rover platforms
 */
class DifferentialDrive {
public:
    /**
     * @brief Constructor
     * @param leftMotorPort Left motor port (1-4)
     * @param rightMotorPort Right motor port (1-4)
     */
    DifferentialDrive(uint8_t leftMotorPort, uint8_t rightMotorPort);
    
    /**
     * @brief Destructor
     */
    ~DifferentialDrive();
    
    /**
     * @brief Initialize both motors
     */
    void begin();
    
    /**
     * @brief Drive forward at specified speed
     * @param speed Speed value (0-255)
     */
    void forward(uint8_t speed);
    
    /**
     * @brief Drive backward at specified speed
     * @param speed Speed value (0-255)
     */
    void backward(uint8_t speed);
    
    /**
     * @brief Turn left (differential)
     * @param speed Turn speed (0-255)
     */
    void turnLeft(uint8_t speed);
    
    /**
     * @brief Turn right (differential)
     * @param speed Turn speed (0-255)
     */
    void turnRight(uint8_t speed);
    
    /**
     * @brief Spin left in place
     * @param speed Spin speed (0-255)
     */
    void spinLeft(uint8_t speed);
    
    /**
     * @brief Spin right in place
     * @param speed Spin speed (0-255)
     */
    void spinRight(uint8_t speed);
    
    /**
     * @brief Tank drive control
     * @param leftSpeed Left motor speed (-255 to 255)
     * @param rightSpeed Right motor speed (-255 to 255)
     */
    void tankDrive(int16_t leftSpeed, int16_t rightSpeed);
    
    /**
     * @brief Arcade drive control
     * @param throttle Forward/backward (-255 to 255)
     * @param steering Left/right (-255 to 255)
     */
    void arcadeDrive(int16_t throttle, int16_t steering);
    
    /**
     * @brief Stop both motors
     */
    void stop();
    
    /**
     * @brief Get reference to left motor
     * @return Reference to left MotorController
     */
    MotorController& getLeftMotor();
    
    /**
     * @brief Get reference to right motor
     * @return Reference to right MotorController
     */
    MotorController& getRightMotor();

private:
    MotorController leftMotor_;
    MotorController rightMotor_;
};

#endif // MOTOR_CONTROLLER_H