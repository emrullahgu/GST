#include "DataLogger.h"
#include "Logger.h"
#include <algorithm>
#include <iomanip>

namespace EmbeddedSim {

DataLogger::DataLogger(const std::string& filename)
    : filename(filename) {
    file = std::make_unique<std::ofstream>(filename + ".csv");
    if (!file->is_open()) {
        Logger::getInstance().error("Failed to open data log file: " + filename);
    } else {
        Logger::getInstance().info("Data logger initialized: " + filename);
    }
}

DataLogger::~DataLogger() {
    exportToCSV();
    if (file && file->is_open()) {
        file->close();
    }
}

void DataLogger::registerVariable(const std::string& name) {
    if (std::find(variableNames.begin(), variableNames.end(), name) == variableNames.end()) {
        variableNames.push_back(name);
        Logger::getInstance().debug("Variable registered for logging: " + name);
    }
}

void DataLogger::log(double timestamp, const std::string& variable, double value) {
    // Ensure variable is registered
    registerVariable(variable);
    
    // Get or create data point for this timestamp
    DataPoint* point = getCurrentDataPoint(timestamp);
    if (point) {
        point->values[variable] = value;
    }
}

void DataLogger::logMultiple(double timestamp, const std::map<std::string, double>& values) {
    for (const auto& pair : values) {
        log(timestamp, pair.first, pair.second);
    }
}

void DataLogger::flush() {
    if (file && file->is_open()) {
        file->flush();
    }
}

void DataLogger::exportToCSV() {
    if (!file || !file->is_open()) {
        return;
    }
    
    // Write header
    writeCSVHeader();
    
    // Write data
    for (const auto& point : dataPoints) {
        (*file) << std::fixed << std::setprecision(6) << point.timestamp;
        
        for (const auto& varName : variableNames) {
            (*file) << ",";
            auto it = point.values.find(varName);
            if (it != point.values.end()) {
                (*file) << std::fixed << std::setprecision(6) << it->second;
            } else {
                (*file) << "";  // Empty cell for missing data
            }
        }
        (*file) << "\n";
    }
    
    file->flush();
    Logger::getInstance().info("Data exported to CSV: " + filename + ".csv");
}

void DataLogger::exportToCSV(const std::string& customFilename) {
    filename = customFilename;
    file = std::make_unique<std::ofstream>(filename);
    exportToCSV();
}

std::vector<std::string> DataLogger::getVariableNames() const {
    return variableNames;
}

void DataLogger::clear() {
    dataPoints.clear();
    Logger::getInstance().info("Data logger cleared");
}

DataPoint* DataLogger::getCurrentDataPoint(double timestamp) {
    // Check if last data point has same timestamp
    if (!dataPoints.empty() && dataPoints.back().timestamp == timestamp) {
        return &dataPoints.back();
    }
    
    // Create new data point
    DataPoint newPoint;
    newPoint.timestamp = timestamp;
    dataPoints.push_back(newPoint);
    return &dataPoints.back();
}

void DataLogger::writeCSVHeader() {
    if (!file || !file->is_open()) return;
    
    // Clear file and write header
    file->seekp(0);
    (*file) << "Timestamp";
    for (const auto& varName : variableNames) {
        (*file) << "," << varName;
    }
    (*file) << "\n";
}

} // namespace EmbeddedSim
