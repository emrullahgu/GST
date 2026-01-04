#include "Actuator.h"
#include "Logger.h"

namespace EmbeddedSim {

Actuator::Actuator(const std::string& name, ActuatorType actuatorType)
    : Component(name, ComponentType::ACTUATOR),
      actuatorType(actuatorType),
      currentState(0.0),
      targetState(0.0) {
}

void Actuator::update(double currentTime) {
    (void)currentTime; // Suppress unused parameter warning
    if (!enabled) return;
    
    // Simulate gradual state change (for motors, servos, etc.)
    if (currentState != targetState) {
        double oldState = currentState;
        
        // Simple exponential approach to target
        double delta = targetState - currentState;
        currentState += delta * 0.1; // 10% per time step
        
        // Snap to target if very close
        if (std::abs(delta) < 0.01) {
            currentState = targetState;
        }
        
        // Call callback if state changed significantly
        if (stateChangeCallback && std::abs(currentState - oldState) > 0.01) {
            stateChangeCallback(oldState, currentState);
        }
    }
    
    // Simulate fault conditions
    if (faultActive) {
        if (currentFault == "stuck") {
            // Don't update state
        } else if (currentFault == "jitter") {
            currentState += ((double)rand() / RAND_MAX - 0.5) * 0.1;
        }
    }
}

void Actuator::setState(double value) {
    targetState = value;
    
    // For binary actuators, snap immediately
    if (actuatorType == ActuatorType::LED || actuatorType == ActuatorType::RELAY) {
        currentState = value;
    }
    
    Logger::getInstance().debug(name + " set to: " + std::to_string(value));
}

void Actuator::toggle() {
    setState(currentState > 0.5 ? 0.0 : 1.0);
}

void Actuator::setStateChangeCallback(std::function<void(double, double)> callback) {
    stateChangeCallback = callback;
}

} // namespace EmbeddedSim
