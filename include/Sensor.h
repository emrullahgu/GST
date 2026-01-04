#ifndef SENSOR_H
#define SENSOR_H

#include "Component.h"
#include <functional>
#include <random>

namespace EmbeddedSim {

enum class SensorType {
    TEMPERATURE,
    HUMIDITY,
    PRESSURE,
    DISTANCE,
    LIGHT,
    CUSTOM
};

class Sensor : public Component {
public:
    Sensor(const std::string& name, SensorType sensorType);
    
    void update(double currentTime) override;
    
    // Get current reading
    double getReading() const { return currentReading; }
    
    // Set reading function (for dynamic behavior)
    void setReadingFunction(std::function<double(double)> func);
    
    // Add noise to readings
    void setNoise(double stdDev);
    
    // Set reading range
    void setRange(double min, double max);
    
    // Get sensor type
    SensorType getSensorType() const { return sensorType; }

private:
    SensorType sensorType;
    double currentReading;
    double minValue;
    double maxValue;
    double noiseStdDev;
    
    std::function<double(double)> readingFunction;
    std::mt19937 rng;
    std::normal_distribution<double> noiseDist;
    
    double generateDefaultReading(double time);
};

} // namespace EmbeddedSim

#endif // SENSOR_H
