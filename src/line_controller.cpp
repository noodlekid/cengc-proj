/**
 * @file LineDetector.cpp
 * @brief Implementation of KY-033 line detector controller
 */

#include "line_detector.h"

// ============================================================================
// LineDetector Implementation
// ============================================================================

LineDetector::LineDetector(uint8_t digitalPin, uint8_t analogPin)
    : digitalPin_(digitalPin)
    , analogPin_(analogPin)
    , hasAnalog_(analogPin != 255)
    , lightValue_(1023)
    , darkValue_(0)
    , isCalibrated_(false)
    , lastDigital_(false)
    , lastAnalog_(0)
    , debug_(false)
{
}

void LineDetector::begin() {
    pinMode(digitalPin_, INPUT);
    
    if (hasAnalog_) {
        pinMode(analogPin_, INPUT);
    }
    
    // Initial reading
    lastDigital_ = digitalRead(digitalPin_);
    if (hasAnalog_) {
        lastAnalog_ = analogRead(analogPin_);
    }
    
    if (debug_) {
        Serial.print("LineDetector initialized on D");
        Serial.print(digitalPin_);
        if (hasAnalog_) {
            Serial.print(", A");
            Serial.print(analogPin_);
        }
        Serial.println();
    }
}

bool LineDetector::isLineDetected() {
    // Digital output is LOW when dark line detected
    lastDigital_ = digitalRead(digitalPin_);
    
    if (debug_) {
        Serial.print("Digital: ");
        Serial.print(lastDigital_ ? "LIGHT" : "DARK");
        Serial.println();
    }
    
    return !lastDigital_;  // Return true when line (dark) detected
}

int16_t LineDetector::readAnalog() {
    if (!hasAnalog_) {
        return -1;
    }
    
    lastAnalog_ = analogRead(analogPin_);
    
    if (debug_) {
        Serial.print("Analog: ");
        Serial.print(lastAnalog_);
        Serial.println();
    }
    
    return lastAnalog_;
}

uint8_t LineDetector::readAnalogPercent() {
    if (!hasAnalog_) {
        return 0;
    }
    
    int16_t value = readAnalog();
    return mapToPercent(value);
}

SurfaceType LineDetector::getSurfaceType() {
    bool digital = isLineDetected();
    
    if (hasAnalog_) {
        int16_t analog = readAnalog();
        uint8_t percent = mapToPercent(analog);
        
        // Use analog for more nuanced detection
        if (percent < 30) {
            return SURFACE_DARK;
        } else if (percent > 70) {
            return SURFACE_LIGHT;
        } else {
            return SURFACE_UNKNOWN;
        }
    } else {
        // Digital only
        return digital ? SURFACE_DARK : SURFACE_LIGHT;
    }
}

void LineDetector::calibrateLight() {
    if (!hasAnalog_) {
        Serial.println("Warning: Analog pin not configured, calibration limited");
        return;
    }
    
    // Take multiple readings and average
    int32_t sum = 0;
    const uint8_t samples = 10;
    
    for (uint8_t i = 0; i < samples; i++) {
        sum += analogRead(analogPin_);
        delay(10);
    }
    
    lightValue_ = sum / samples;
    
    if (debug_) {
        Serial.print("Light calibrated: ");
        Serial.println(lightValue_);
    }
    
    // Check if we have both calibrations
    if (darkValue_ < lightValue_ - 50) {
        isCalibrated_ = true;
    }
}

void LineDetector::calibrateDark() {
    if (!hasAnalog_) {
        Serial.println("Warning: Analog pin not configured, calibration limited");
        return;
    }
    
    // Take multiple readings and average
    int32_t sum = 0;
    const uint8_t samples = 10;
    
    for (uint8_t i = 0; i < samples; i++) {
        sum += analogRead(analogPin_);
        delay(10);
    }
    
    darkValue_ = sum / samples;
    
    if (debug_) {
        Serial.print("Dark calibrated: ");
        Serial.println(darkValue_);
    }
    
    // Check if we have both calibrations
    if (lightValue_ > darkValue_ + 50) {
        isCalibrated_ = true;
    }
}

bool LineDetector::isCalibrated() const {
    return isCalibrated_;
}

void LineDetector::resetCalibration() {
    lightValue_ = 1023;
    darkValue_ = 0;
    isCalibrated_ = false;
    
    if (debug_) {
        Serial.println("Calibration reset");
    }
}

bool LineDetector::getLastReading() const {
    return lastDigital_;
}

int16_t LineDetector::getLastAnalog() const {
    return lastAnalog_;
}

void LineDetector::setDebug(bool enable) {
    debug_ = enable;
}

uint8_t LineDetector::mapToPercent(int16_t value) {
    if (!isCalibrated_) {
        // Use default mapping if not calibrated
        return map(value, 0, 1023, 0, 100);
    }
    
    // Map using calibration values
    int16_t percent = map(value, darkValue_, lightValue_, 0, 100);
    return constrain(percent, 0, 100);
}

// ============================================================================
// MultiLineDetector Implementation
// ============================================================================

MultiLineDetector::MultiLineDetector(uint8_t numSensors)
    : numSensors_(numSensors)
{
    sensors_ = new LineDetector*[numSensors_];
    for (uint8_t i = 0; i < numSensors_; i++) {
        sensors_[i] = nullptr;
    }
}

MultiLineDetector::~MultiLineDetector() {
    // Note: We don't delete the LineDetector objects themselves
    // as they may be managed elsewhere
    delete[] sensors_;
}

void MultiLineDetector::addSensor(uint8_t index, LineDetector* sensor) {
    if (index < numSensors_) {
        sensors_[index] = sensor;
    }
}

void MultiLineDetector::begin() {
    for (uint8_t i = 0; i < numSensors_; i++) {
        if (sensors_[i] != nullptr) {
            sensors_[i]->begin();
        }
    }
}

void MultiLineDetector::readAll(bool* results) {
    for (uint8_t i = 0; i < numSensors_; i++) {
        if (sensors_[i] != nullptr) {
            results[i] = sensors_[i]->isLineDetected();
        } else {
            results[i] = false;
        }
    }
}

int8_t MultiLineDetector::getLinePosition() {
    // Calculate weighted average position
    // Returns -100 (far left) to +100 (far right), 0 = centered
    
    int32_t weightedSum = 0;
    uint8_t activeCount = 0;
    
    for (uint8_t i = 0; i < numSensors_; i++) {
        if (sensors_[i] != nullptr && sensors_[i]->isLineDetected()) {
            // Calculate position weight: -100 for leftmost, +100 for rightmost
            int16_t weight = map(i, 0, numSensors_ - 1, -100, 100);
            weightedSum += weight;
            activeCount++;
        }
    }
    
    if (activeCount == 0) {
        return 0;  // No line detected, return center
    }
    
    return weightedSum / activeCount;
}

bool MultiLineDetector::isLineDetected() {
    for (uint8_t i = 0; i < numSensors_; i++) {
        if (sensors_[i] != nullptr && sensors_[i]->isLineDetected()) {
            return true;
        }
    }
    return false;
}

uint8_t MultiLineDetector::getActiveSensorCount() {
    uint8_t count = 0;
    for (uint8_t i = 0; i < numSensors_; i++) {
        if (sensors_[i] != nullptr && sensors_[i]->isLineDetected()) {
            count++;
        }
    }
    return count;
}

uint8_t MultiLineDetector::getPattern() {
    uint8_t pattern = 0;
    for (uint8_t i = 0; i < numSensors_ && i < 8; i++) {
        if (sensors_[i] != nullptr && sensors_[i]->isLineDetected()) {
            pattern |= (1 << i);
        }
    }
    return pattern;
}

void MultiLineDetector::calibrateAll(bool onLight) {
    Serial.print("Calibrating all sensors on ");
    Serial.print(onLight ? "LIGHT" : "DARK");
    Serial.println(" surface...");
    
    delay(1000);  // Give user time to position sensors
    
    for (uint8_t i = 0; i < numSensors_; i++) {
        if (sensors_[i] != nullptr) {
            if (onLight) {
                sensors_[i]->calibrateLight();
            } else {
                sensors_[i]->calibrateDark();
            }
        }
    }
    
    Serial.println("Calibration complete!");
}