#ifndef ACTUATOR_H
#define ACTUATOR_H

#include "Component.h"
#include <functional>

namespace EmbeddedSim {

enum class ActuatorType {
    LED,
    MOTOR,
    RELAY,
    SERVO,
    PWM_OUTPUT,
    CUSTOM
};

class Actuator : public Component {
public:
    Actuator(const std::string& name, ActuatorType actuatorType);
    
    void update(double currentTime) override;
    
    // Set actuator state/value
    void setState(double value);
    double getState() const { return currentState; }
    
    // Toggle for binary actuators (LED, relay)
    void toggle();
    void turnOn() { setState(1.0); }
    void turnOff() { setState(0.0); }
    
    // Set callback for when state changes
    void setStateChangeCallback(std::function<void(double, double)> callback);
    
    // Get actuator type
    ActuatorType getActuatorType() const { return actuatorType; }

private:
    ActuatorType actuatorType;
    double currentState;
    double targetState;
    std::function<void(double, double)> stateChangeCallback;
};

} // namespace EmbeddedSim

#endif // ACTUATOR_H
