#ifndef STATISTICS_H
#define STATISTICS_H

#include <vector>
#include <string>
#include <map>

namespace EmbeddedSim {

struct StatisticalSummary {
    double mean;
    double median;
    double stdDev;
    double min;
    double max;
    double range;
    size_t count;
    
    void print(const std::string& name) const;
};

class Statistics {
public:
    // Add data point
    static void addSample(const std::string& variable, double value);
    
    // Calculate statistics for a variable
    static StatisticalSummary calculate(const std::string& variable);
    
    // Calculate for all variables
    static std::map<std::string, StatisticalSummary> calculateAll();
    
    // Print statistics
    static void printSummary(const std::string& variable);
    static void printAllSummaries();
    
    // Clear data
    static void clear();
    static void clear(const std::string& variable);
    
    // Get raw data
    static std::vector<double> getData(const std::string& variable);

private:
    static std::map<std::string, std::vector<double>> data;
    
    static double calculateMean(const std::vector<double>& values);
    static double calculateMedian(std::vector<double> values);
    static double calculateStdDev(const std::vector<double>& values, double mean);
    static double calculateMin(const std::vector<double>& values);
    static double calculateMax(const std::vector<double>& values);
};

} // namespace EmbeddedSim

#endif // STATISTICS_H
