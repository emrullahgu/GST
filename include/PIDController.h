#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

#include <string>

namespace EmbeddedSim {

class PIDController {
public:
    PIDController(const std::string& name, double kp, double ki, double kd);
    
    // Calculate control output
    double compute(double setpoint, double measurement, double dt);
    
    // Reset controller state
    void reset();
    
    // Tune parameters
    void setGains(double kp, double ki, double kd);
    void setKp(double kp) { this->kp = kp; }
    void setKi(double ki) { this->ki = ki; }
    void setKd(double kd) { this->kd = kd; }
    
    // Output limits
    void setOutputLimits(double min, double max);
    
    // Integral windup protection
    void setIntegralLimits(double min, double max);
    
    // Anti-windup
    void enableAntiWindup(bool enable) { antiWindup = enable; }
    
    // Derivative filtering
    void setDerivativeFilter(double alpha);
    
    // Get current state
    double getError() const { return error; }
    double getIntegral() const { return integral; }
    double getDerivative() const { return derivative; }
    double getOutput() const { return output; }
    
    // Get tuning parameters
    double getKp() const { return kp; }
    double getKi() const { return ki; }
    double getKd() const { return kd; }
    
    std::string getName() const { return name; }

private:
    std::string name;
    
    // PID gains
    double kp, ki, kd;
    
    // State variables
    double error;
    double lastError;
    double integral;
    double derivative;
    double lastDerivative;
    double output;
    
    // Limits
    double outputMin, outputMax;
    double integralMin, integralMax;
    
    // Options
    bool antiWindup;
    double derivativeFilterAlpha;  // Low-pass filter coefficient (0-1)
    
    double clamp(double value, double min, double max);
};

} // namespace EmbeddedSim

#endif // PID_CONTROLLER_H
