#ifndef DATA_LOGGER_H
#define DATA_LOGGER_H

#include <string>
#include <vector>
#include <fstream>
#include <map>
#include <memory>

namespace EmbeddedSim {

struct DataPoint {
    double timestamp;
    std::map<std::string, double> values;
};

class DataLogger {
public:
    DataLogger(const std::string& filename);
    ~DataLogger();
    
    // Register a variable to log
    void registerVariable(const std::string& name);
    
    // Log a data point
    void log(double timestamp, const std::string& variable, double value);
    void logMultiple(double timestamp, const std::map<std::string, double>& values);
    
    // Flush data to file
    void flush();
    
    // Export to CSV
    void exportToCSV();
    void exportToCSV(const std::string& filename);
    
    // Get statistics
    size_t getDataPointCount() const { return dataPoints.size(); }
    std::vector<std::string> getVariableNames() const;
    
    // Clear data
    void clear();

private:
    std::string filename;
    std::vector<std::string> variableNames;
    std::vector<DataPoint> dataPoints;
    std::unique_ptr<std::ofstream> file;
    
    DataPoint* getCurrentDataPoint(double timestamp);
    void writeCSVHeader();
};

} // namespace EmbeddedSim

#endif // DATA_LOGGER_H
