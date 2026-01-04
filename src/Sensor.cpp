#include "Sensor.h"
#include "Logger.h"
#include <cmath>

namespace EmbeddedSim {

Sensor::Sensor(const std::string& name, SensorType sensorType)
    : Component(name, ComponentType::SENSOR),
      sensorType(sensorType),
      currentReading(0.0),
      minValue(0.0),
      maxValue(100.0),
      noiseStdDev(0.0),
      rng(std::random_device{}()),
      noiseDist(0.0, 1.0) {
}

void Sensor::update(double currentTime) {
    if (!enabled) return;
    
    // Generate base reading
    if (readingFunction) {
        currentReading = readingFunction(currentTime);
    } else {
        currentReading = generateDefaultReading(currentTime);
    }
    
    // Add noise if configured
    if (noiseStdDev > 0.0) {
        currentReading += noiseDist(rng) * noiseStdDev;
    }
    
    // Clamp to range
    if (currentReading < minValue) currentReading = minValue;
    if (currentReading > maxValue) currentReading = maxValue;
    
    // Simulate fault conditions
    if (faultActive) {
        if (currentFault == "stuck_at_zero") {
            currentReading = 0.0;
        } else if (currentFault == "stuck_at_max") {
            currentReading = maxValue;
        } else if (currentFault == "random_noise") {
            currentReading = minValue + (maxValue - minValue) * 
                           (static_cast<double>(rand()) / RAND_MAX);
        }
    }
}

void Sensor::setReadingFunction(std::function<double(double)> func) {
    readingFunction = func;
}

void Sensor::setNoise(double stdDev) {
    noiseStdDev = stdDev;
    noiseDist = std::normal_distribution<double>(0.0, stdDev);
}

void Sensor::setRange(double min, double max) {
    minValue = min;
    maxValue = max;
}

double Sensor::generateDefaultReading(double time) {
    switch (sensorType) {
        case SensorType::TEMPERATURE:
            // Simulate sinusoidal temperature variation
            return 20.0 + 5.0 * std::sin(time * 0.001);
        
        case SensorType::HUMIDITY:
            return 50.0 + 10.0 * std::cos(time * 0.0005);
        
        case SensorType::PRESSURE:
            return 1013.25; // Standard atmospheric pressure
        
        case SensorType::DISTANCE:
            return 100.0 - 20.0 * std::sin(time * 0.002);
        
        case SensorType::LIGHT:
            return 500.0 + 200.0 * std::sin(time * 0.0015);
        
        default:
            return 0.0;
    }
}

} // namespace EmbeddedSim
