#ifndef KALMAN_FILTER_H
#define KALMAN_FILTER_H

#include <vector>
#include <string>

namespace EmbeddedSim {

/**
 * @brief 1D Kalman Filter implementation
 * 
 * Simple Kalman filter for sensor fusion and noise reduction.
 * Useful for smoothing sensor readings and estimating true values.
 */
class KalmanFilter {
public:
    /**
     * @brief Construct a new Kalman Filter
     * 
     * @param processNoise Process noise covariance (Q)
     * @param measurementNoise Measurement noise covariance (R)
     * @param estimationError Initial estimation error covariance (P)
     * @param initialValue Initial state estimate
     */
    KalmanFilter(double processNoise = 0.01, 
                 double measurementNoise = 0.1,
                 double estimationError = 1.0,
                 double initialValue = 0.0);
    
    /**
     * @brief Update filter with new measurement
     * 
     * @param measurement New sensor reading
     * @return Filtered estimate
     */
    double update(double measurement);
    
    /**
     * @brief Predict next state (without measurement)
     * 
     * @return Predicted state
     */
    double predict();
    
    /**
     * @brief Reset filter to initial state
     */
    void reset();
    
    /**
     * @brief Get current estimate
     */
    double getEstimate() const { return state; }
    
    /**
     * @brief Get estimation error (uncertainty)
     */
    double getError() const { return estimationError; }
    
    /**
     * @brief Get Kalman gain from last update
     */
    double getGain() const { return kalmanGain; }
    
    // Tuning parameters
    void setProcessNoise(double q) { processNoise = q; }
    void setMeasurementNoise(double r) { measurementNoise = r; }

private:
    double state;              // Current state estimate (x)
    double estimationError;    // Estimation error covariance (P)
    double processNoise;       // Process noise covariance (Q)
    double measurementNoise;   // Measurement noise covariance (R)
    double kalmanGain;         // Kalman gain (K)
    double initialState;
    double initialError;
};

/**
 * @brief Multi-sensor fusion using Kalman filtering
 */
class SensorFusion {
public:
    SensorFusion();
    
    /**
     * @brief Add sensor to fusion system
     */
    void addSensor(const std::string& name, double weight = 1.0);
    
    /**
     * @brief Update with measurements from all sensors
     */
    double update(const std::vector<double>& measurements);
    
    /**
     * @brief Get fused estimate
     */
    double getFusedValue() const { return fusedValue; }
    
    /**
     * @brief Get number of sensors
     */
    size_t getSensorCount() const { return sensorWeights.size(); }

private:
    std::vector<std::string> sensorNames;
    std::vector<double> sensorWeights;
    std::vector<KalmanFilter> filters;
    double fusedValue;
    
    void normalizeWeights();
};

} // namespace EmbeddedSim

#endif // KALMAN_FILTER_H
