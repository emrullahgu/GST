#include "ConfigManager.h"
#include "Logger.h"
#include <sstream>
#include <algorithm>
#include <iostream>

namespace EmbeddedSim {

ConfigManager::ConfigManager() {
}

ConfigManager::~ConfigManager() {
}

ConfigManager& ConfigManager::getInstance() {
    static ConfigManager instance;
    return instance;
}

bool ConfigManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        Logger::getInstance().error("Failed to open config file: " + filename);
        return false;
    }
    
    config.clear();
    std::string line;
    int lineNumber = 0;
    
    while (std::getline(file, line)) {
        lineNumber++;
        line = trim(line);
        
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }
        
        auto [key, value] = parseLine(line);
        if (!key.empty()) {
            config[key] = value;
        } else {
            Logger::getInstance().warning("Invalid config line " + 
                                         std::to_string(lineNumber) + ": " + line);
        }
    }
    
    file.close();
    Logger::getInstance().info("Configuration loaded from: " + filename + 
                              " (" + std::to_string(config.size()) + " entries)");
    return true;
}

bool ConfigManager::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        Logger::getInstance().error("Failed to create config file: " + filename);
        return false;
    }
    
    file << "# Embedded System Simulator Configuration\n";
    file << "# Auto-generated file\n\n";
    
    for (const auto& [key, value] : config) {
        file << key << " = " << value << "\n";
    }
    
    file.close();
    Logger::getInstance().info("Configuration saved to: " + filename);
    return true;
}

std::string ConfigManager::getString(const std::string& key, const std::string& defaultValue) {
    auto it = config.find(key);
    return (it != config.end()) ? it->second : defaultValue;
}

int ConfigManager::getInt(const std::string& key, int defaultValue) {
    auto it = config.find(key);
    if (it != config.end()) {
        try {
            return std::stoi(it->second);
        } catch (...) {
            Logger::getInstance().warning("Failed to parse int for key: " + key);
        }
    }
    return defaultValue;
}

double ConfigManager::getDouble(const std::string& key, double defaultValue) {
    auto it = config.find(key);
    if (it != config.end()) {
        try {
            return std::stod(it->second);
        } catch (...) {
            Logger::getInstance().warning("Failed to parse double for key: " + key);
        }
    }
    return defaultValue;
}

bool ConfigManager::getBool(const std::string& key, bool defaultValue) {
    auto it = config.find(key);
    if (it != config.end()) {
        std::string value = it->second;
        std::transform(value.begin(), value.end(), value.begin(), ::tolower);
        return (value == "true" || value == "1" || value == "yes" || value == "on");
    }
    return defaultValue;
}

void ConfigManager::setString(const std::string& key, const std::string& value) {
    config[key] = value;
}

void ConfigManager::setInt(const std::string& key, int value) {
    config[key] = std::to_string(value);
}

void ConfigManager::setDouble(const std::string& key, double value) {
    config[key] = std::to_string(value);
}

void ConfigManager::setBool(const std::string& key, bool value) {
    config[key] = value ? "true" : "false";
}

bool ConfigManager::hasKey(const std::string& key) const {
    return config.find(key) != config.end();
}

void ConfigManager::clear() {
    config.clear();
}

void ConfigManager::printAll() const {
    std::cout << "\n=== Configuration ===\n";
    for (const auto& [key, value] : config) {
        std::cout << key << " = " << value << "\n";
    }
    std::cout << "====================\n\n";
}

std::string ConfigManager::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

std::pair<std::string, std::string> ConfigManager::parseLine(const std::string& line) {
    size_t pos = line.find('=');
    if (pos == std::string::npos) {
        return {"", ""};
    }
    
    std::string key = trim(line.substr(0, pos));
    std::string value = trim(line.substr(pos + 1));
    
    return {key, value};
}

} // namespace EmbeddedSim
