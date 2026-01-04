#include "KalmanFilter.h"
#include <cmath>
#include <numeric>

namespace EmbeddedSim {

KalmanFilter::KalmanFilter(double processNoise, double measurementNoise,
                           double estimationError, double initialValue)
    : state(initialValue),
      estimationError(estimationError),
      processNoise(processNoise),
      measurementNoise(measurementNoise),
      kalmanGain(0.0),
      initialState(initialValue),
      initialError(estimationError) {
}

double KalmanFilter::update(double measurement) {
    // Prediction step
    // state remains same (simple model)
    estimationError += processNoise;
    
    // Update step
    // Calculate Kalman gain
    kalmanGain = estimationError / (estimationError + measurementNoise);
    
    // Update estimate with measurement
    state = state + kalmanGain * (measurement - state);
    
    // Update estimation error
    estimationError = (1.0 - kalmanGain) * estimationError;
    
    return state;
}

double KalmanFilter::predict() {
    // Simple prediction (no control input)
    estimationError += processNoise;
    return state;
}

void KalmanFilter::reset() {
    state = initialState;
    estimationError = initialError;
    kalmanGain = 0.0;
}

// SensorFusion implementation

SensorFusion::SensorFusion() : fusedValue(0.0) {
}

void SensorFusion::addSensor(const std::string& name, double weight) {
    sensorNames.push_back(name);
    sensorWeights.push_back(weight);
    filters.emplace_back(0.01, 0.1, 1.0, 0.0);
    normalizeWeights();
}

double SensorFusion::update(const std::vector<double>& measurements) {
    if (measurements.size() != filters.size()) {
        return fusedValue;  // Size mismatch
    }
    
    fusedValue = 0.0;
    
    // Update each Kalman filter and compute weighted average
    for (size_t i = 0; i < filters.size(); ++i) {
        double filtered = filters[i].update(measurements[i]);
        fusedValue += filtered * sensorWeights[i];
    }
    
    return fusedValue;
}

void SensorFusion::normalizeWeights() {
    double sum = std::accumulate(sensorWeights.begin(), sensorWeights.end(), 0.0);
    if (sum > 0.0) {
        for (auto& weight : sensorWeights) {
            weight /= sum;
        }
    }
}

} // namespace EmbeddedSim
