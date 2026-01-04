#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

namespace EmbeddedSim {

/**
 * @brief Base exception class for the simulator
 */
class SimulatorException : public std::exception {
public:
    explicit SimulatorException(const std::string& message) 
        : message_(message) {}
    
    virtual const char* what() const noexcept override {
        return message_.c_str();
    }

protected:
    std::string message_;
};

/**
 * @brief Configuration-related exception
 */
class ConfigException : public SimulatorException {
public:
    explicit ConfigException(const std::string& message)
        : SimulatorException("Config Error: " + message) {}
};

/**
 * @brief Component-related exception
 */
class ComponentException : public SimulatorException {
public:
    explicit ComponentException(const std::string& message)
        : SimulatorException("Component Error: " + message) {}
};

/**
 * @brief Simulation-related exception
 */
class SimulationException : public SimulatorException {
public:
    explicit SimulationException(const std::string& message)
        : SimulatorException("Simulation Error: " + message) {}
};

/**
 * @brief Data logging exception
 */
class DataLogException : public SimulatorException {
public:
    explicit DataLogException(const std::string& message)
        : SimulatorException("Data Log Error: " + message) {}
};

/**
 * @brief Task scheduling exception
 */
class TaskSchedulingException : public SimulatorException {
public:
    explicit TaskSchedulingException(const std::string& message)
        : SimulatorException("Task Scheduling Error: " + message) {}
};

/**
 * @brief Invalid parameter exception
 */
class InvalidParameterException : public SimulatorException {
public:
    explicit InvalidParameterException(const std::string& parameter, const std::string& reason)
        : SimulatorException("Invalid Parameter '" + parameter + "': " + reason) {}
};

/**
 * @brief Resource not found exception
 */
class ResourceNotFoundException : public SimulatorException {
public:
    explicit ResourceNotFoundException(const std::string& resource)
        : SimulatorException("Resource Not Found: " + resource) {}
};

} // namespace EmbeddedSim

#endif // EXCEPTIONS_H
