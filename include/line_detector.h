/**
 * @file LineDetector.h
 * @brief Controller class for KY-033 line tracking sensor module
 * @author Mat
 * @date 2024
 * 
 * KY-033 Line Tracking Sensor Module
 * ----------------------------------
 * The KY-033 uses infrared reflection to detect dark lines on light surfaces
 * or light lines on dark surfaces.
 * 
 * Hardware Components:
 * - IR LED (transmitter): Emits infrared light
 * - Phototransistor (receiver): Detects reflected IR light
 * - LM393 comparator: Converts analog signal to digital
 * - Potentiometer: Adjusts detection threshold
 * 
 * Operating Principle:
 * 1. IR LED emits infrared light toward the surface
 * 2. Light reflects back differently based on surface color:
 *    - Light/white surfaces: HIGH reflection (more IR bounces back)
 *    - Dark/black surfaces: LOW reflection (IR absorbed)
 * 3. Phototransistor detects reflected IR intensity
 * 4. Comparator outputs digital signal based on threshold
 * 
 * Outputs:
 * - Digital Output (DO): HIGH = light surface, LOW = dark line detected
 * - Analog Output (AO): 0-1023 proportional to reflected light intensity
 * 
 * Typical Detection Range: 1-3cm from surface
 * Operating Voltage: 3.3V - 5V
 * 
 * Pinout:
 * - VCC: Power supply (5V)
 * - GND: Ground
 * - DO: Digital output pin
 * - AO: Analog output pin
 */

#ifndef LINE_DETECTOR_H
#define LINE_DETECTOR_H

#include <Arduino.h>
#include <stdint.h>

/**
 * @enum SurfaceType
 * @brief Type of surface detected
 */
enum SurfaceType {
    SURFACE_DARK = 0,   // Dark/black line detected
    SURFACE_LIGHT = 1,  // Light/white surface detected
    SURFACE_UNKNOWN = 2 // Ambiguous reading
};

/**
 * @class LineDetector
 * @brief Controller for KY-033 line tracking sensor
 */
class LineDetector {
public:
    /**
     * @brief Constructor
     * @param digitalPin Arduino pin connected to DO
     * @param analogPin Arduino pin connected to AO (optional, use 255 if not connected)
     */
    LineDetector(uint8_t digitalPin, uint8_t analogPin = 255);
    
    /**
     * @brief Initialize the sensor
     */
    void begin();
    
    /**
     * @brief Read digital output (line detected or not)
     * @return true if dark line detected, false if light surface
     */
    bool isLineDetected();
    
    /**
     * @brief Read analog value (0-1023)
     * @return Raw analog value, or -1 if analog pin not configured
     */
    int16_t readAnalog();
    
    /**
     * @brief Read calibrated analog value (0-100%)
     * @return Percentage (0 = darkest, 100 = lightest)
     */
    uint8_t readAnalogPercent();
    
    /**
     * @brief Get surface type
     * @return SurfaceType enum value
     */
    SurfaceType getSurfaceType();
    
    /**
     * @brief Calibrate sensor - read current surface as "light"
     * Call this over a white/light surface
     */
    void calibrateLight();
    
    /**
     * @brief Calibrate sensor - read current surface as "dark"
     * Call this over a black/dark surface
     */
    void calibrateDark();
    
    /**
     * @brief Check if sensor is calibrated
     * @return true if both light and dark calibration done
     */
    bool isCalibrated() const;
    
    /**
     * @brief Reset calibration
     */
    void resetCalibration();
    
    /**
     * @brief Get last digital reading
     * @return Last digital state
     */
    bool getLastReading() const;
    
    /**
     * @brief Get last analog reading
     * @return Last analog value
     */
    int16_t getLastAnalog() const;
    
    /**
     * @brief Enable/disable debug output
     * @param enable true to enable serial debug output
     */
    void setDebug(bool enable);

private:
    uint8_t digitalPin_;
    uint8_t analogPin_;
    bool hasAnalog_;
    
    // Calibration values
    int16_t lightValue_;
    int16_t darkValue_;
    bool isCalibrated_;
    
    // Last readings
    bool lastDigital_;
    int16_t lastAnalog_;
    
    // Debug flag
    bool debug_;
    
    /**
     * @brief Map analog value to percentage using calibration
     * @param value Raw analog reading
     * @return Percentage (0-100)
     */
    uint8_t mapToPercent(int16_t value);
};

/**
 * @class MultiLineDetector
 * @brief Controller for multiple line sensors (e.g., 3-5 sensor array)
 */
class MultiLineDetector {
public:
    /**
     * @brief Constructor
     * @param numSensors Number of sensors in array
     */
    MultiLineDetector(uint8_t numSensors);
    
    /**
     * @brief Destructor
     */
    ~MultiLineDetector();
    
    /**
     * @brief Add a sensor to the array
     * @param index Sensor index (0 to numSensors-1)
     * @param sensor Pointer to LineDetector object
     */
    void addSensor(uint8_t index, LineDetector* sensor);
    
    /**
     * @brief Initialize all sensors
     */
    void begin();
    
    /**
     * @brief Read all sensors
     * @param results Array to store results (must be size numSensors)
     */
    void readAll(bool* results);
    
    /**
     * @brief Get line position (-100 to 100, 0 = centered)
     * @return Position value (negative = left, positive = right)
     */
    int8_t getLinePosition();
    
    /**
     * @brief Check if line is detected by any sensor
     * @return true if at least one sensor detects line
     */
    bool isLineDetected();
    
    /**
     * @brief Get number of sensors detecting line
     * @return Count of sensors on line
     */
    uint8_t getActiveSensorCount();
    
    /**
     * @brief Get bit pattern of sensor readings
     * @return Bit pattern (bit 0 = sensor 0, etc.)
     */
    uint8_t getPattern();
    
    /**
     * @brief Calibrate all sensors
     * @param onLight true if calibrating on light surface
     */
    void calibrateAll(bool onLight);

private:
    uint8_t numSensors_;
    LineDetector** sensors_;
};

#endif // LINE_DETECTOR_H