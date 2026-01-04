#ifndef CONFIG_MANAGER_H
#define CONFIG_MANAGER_H

#include <string>
#include <map>
#include <memory>
#include <fstream>

namespace EmbeddedSim {

/**
 * @brief Configuration management system
 * 
 * Supports loading/saving configuration from files.
 * Thread-safe singleton pattern.
 */
class ConfigManager {
public:
    static ConfigManager& getInstance();
    
    // Load configuration from file
    bool loadFromFile(const std::string& filename);
    
    // Save configuration to file
    bool saveToFile(const std::string& filename);
    
    // Get configuration values
    std::string getString(const std::string& key, const std::string& defaultValue = "");
    int getInt(const std::string& key, int defaultValue = 0);
    double getDouble(const std::string& key, double defaultValue = 0.0);
    bool getBool(const std::string& key, bool defaultValue = false);
    
    // Set configuration values
    void setString(const std::string& key, const std::string& value);
    void setInt(const std::string& key, int value);
    void setDouble(const std::string& key, double value);
    void setBool(const std::string& key, bool value);
    
    // Check if key exists
    bool hasKey(const std::string& key) const;
    
    // Clear all configuration
    void clear();
    
    // Print all configuration
    void printAll() const;

private:
    ConfigManager();
    ~ConfigManager();
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;
    
    std::map<std::string, std::string> config;
    
    std::string trim(const std::string& str);
    std::pair<std::string, std::string> parseLine(const std::string& line);
};

} // namespace EmbeddedSim

#endif // CONFIG_MANAGER_H
