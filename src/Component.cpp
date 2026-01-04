#include "Component.h"
#include "Logger.h"

namespace EmbeddedSim {

Component::Component(const std::string& name, ComponentType type)
    : name(name), type(type), enabled(true), faultActive(false) {
}

void Component::injectFault(const std::string& faultType) {
    faultActive = true;
    currentFault = faultType;
    Logger::getInstance().warning("Fault injected: " + faultType);
}

} // namespace EmbeddedSim
