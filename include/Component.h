#ifndef COMPONENT_H
#define COMPONENT_H

#include <string>
#include <functional>

namespace EmbeddedSim {

enum class ComponentType {
    SENSOR,
    ACTUATOR,
    CONTROLLER,
    TIMER
};

class Component {
public:
    Component(const std::string& name, ComponentType type);
    virtual ~Component() = default;

    // Update component state (called every simulation step)
    virtual void update(double currentTime) = 0;
    
    // Get component name
    std::string getName() const { return name; }
    
    // Get component type
    ComponentType getType() const { return type; }
    
    // Enable/disable component
    void setEnabled(bool enabled) { this->enabled = enabled; }
    bool isEnabled() const { return enabled; }
    
    // Fault injection
    virtual void injectFault(const std::string& faultType);
    bool hasFault() const { return faultActive; }

protected:
    std::string name;
    ComponentType type;
    bool enabled;
    bool faultActive;
    std::string currentFault;
};

} // namespace EmbeddedSim

#endif // COMPONENT_H
