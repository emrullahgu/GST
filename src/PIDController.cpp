#include "PIDController.h"
#include <algorithm>
#include <cmath>

namespace EmbeddedSim {

PIDController::PIDController(const std::string& name, double kp, double ki, double kd)
    : name(name), kp(kp), ki(ki), kd(kd),
      error(0.0), lastError(0.0), integral(0.0), derivative(0.0),
      lastDerivative(0.0), output(0.0),
      outputMin(-1e9), outputMax(1e9),
      integralMin(-1e9), integralMax(1e9),
      antiWindup(true), derivativeFilterAlpha(1.0) {
}

double PIDController::compute(double setpoint, double measurement, double dt) {
    if (dt <= 0.0) {
        return output;  // Invalid time step
    }
    
    // Calculate error
    error = setpoint - measurement;
    
    // Proportional term
    double p_term = kp * error;
    
    // Integral term
    integral += error * dt;
    integral = clamp(integral, integralMin, integralMax);
    double i_term = ki * integral;
    
    // Derivative term (with filtering to reduce noise)
    double raw_derivative = (error - lastError) / dt;
    derivative = derivativeFilterAlpha * raw_derivative + 
                 (1.0 - derivativeFilterAlpha) * lastDerivative;
    double d_term = kd * derivative;
    
    // Compute output
    double unclamped_output = p_term + i_term + d_term;
    output = clamp(unclamped_output, outputMin, outputMax);
    
    // Anti-windup: back-calculate integral if output is saturated
    if (antiWindup && unclamped_output != output) {
        // Reduce integral to prevent windup
        double excess = unclamped_output - output;
        integral -= excess * dt / (ki + 1e-6);  // Avoid division by zero
        integral = clamp(integral, integralMin, integralMax);
    }
    
    // Update state
    lastError = error;
    lastDerivative = derivative;
    
    return output;
}

void PIDController::reset() {
    error = 0.0;
    lastError = 0.0;
    integral = 0.0;
    derivative = 0.0;
    lastDerivative = 0.0;
    output = 0.0;
}

void PIDController::setGains(double kp, double ki, double kd) {
    this->kp = kp;
    this->ki = ki;
    this->kd = kd;
}

void PIDController::setOutputLimits(double min, double max) {
    outputMin = min;
    outputMax = max;
}

void PIDController::setIntegralLimits(double min, double max) {
    integralMin = min;
    integralMax = max;
}

void PIDController::setDerivativeFilter(double alpha) {
    derivativeFilterAlpha = std::max(0.0, std::min(1.0, alpha));
}

double PIDController::clamp(double value, double min, double max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

} // namespace EmbeddedSim
