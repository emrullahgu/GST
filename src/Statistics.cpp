#include "Statistics.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <limits>

namespace EmbeddedSim {

// Static member initialization
std::map<std::string, std::vector<double>> Statistics::data;

void StatisticalSummary::print(const std::string& name) const {
    std::cout << "\n=== Statistics for " << name << " ===\n";
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Count:     " << count << "\n";
    std::cout << "Mean:      " << mean << "\n";
    std::cout << "Median:    " << median << "\n";
    std::cout << "Std Dev:   " << stdDev << "\n";
    std::cout << "Min:       " << min << "\n";
    std::cout << "Max:       " << max << "\n";
    std::cout << "Range:     " << range << "\n";
    std::cout << "=================================\n";
}

void Statistics::addSample(const std::string& variable, double value) {
    data[variable].push_back(value);
}

StatisticalSummary Statistics::calculate(const std::string& variable) {
    StatisticalSummary summary;
    
    auto it = data.find(variable);
    if (it == data.end() || it->second.empty()) {
        summary.mean = 0.0;
        summary.median = 0.0;
        summary.stdDev = 0.0;
        summary.min = 0.0;
        summary.max = 0.0;
        summary.range = 0.0;
        summary.count = 0;
        return summary;
    }
    
    const auto& values = it->second;
    
    summary.count = values.size();
    summary.mean = calculateMean(values);
    summary.median = calculateMedian(values);
    summary.stdDev = calculateStdDev(values, summary.mean);
    summary.min = calculateMin(values);
    summary.max = calculateMax(values);
    summary.range = summary.max - summary.min;
    
    return summary;
}

std::map<std::string, StatisticalSummary> Statistics::calculateAll() {
    std::map<std::string, StatisticalSummary> results;
    
    for (const auto& pair : data) {
        results[pair.first] = calculate(pair.first);
    }
    
    return results;
}

void Statistics::printSummary(const std::string& variable) {
    auto summary = calculate(variable);
    summary.print(variable);
}

void Statistics::printAllSummaries() {
    std::cout << "\n========== Statistical Analysis ==========\n";
    
    for (const auto& pair : data) {
        printSummary(pair.first);
    }
    
    std::cout << "==========================================\n";
}

void Statistics::clear() {
    data.clear();
}

void Statistics::clear(const std::string& variable) {
    data.erase(variable);
}

std::vector<double> Statistics::getData(const std::string& variable) {
    auto it = data.find(variable);
    if (it != data.end()) {
        return it->second;
    }
    return std::vector<double>();
}

double Statistics::calculateMean(const std::vector<double>& values) {
    if (values.empty()) return 0.0;
    
    double sum = 0.0;
    for (double val : values) {
        sum += val;
    }
    return sum / values.size();
}

double Statistics::calculateMedian(std::vector<double> values) {
    if (values.empty()) return 0.0;
    
    std::sort(values.begin(), values.end());
    size_t n = values.size();
    
    if (n % 2 == 0) {
        return (values[n/2 - 1] + values[n/2]) / 2.0;
    } else {
        return values[n/2];
    }
}

double Statistics::calculateStdDev(const std::vector<double>& values, double mean) {
    if (values.size() <= 1) return 0.0;
    
    double sumSquaredDiff = 0.0;
    for (double val : values) {
        double diff = val - mean;
        sumSquaredDiff += diff * diff;
    }
    
    return std::sqrt(sumSquaredDiff / (values.size() - 1));
}

double Statistics::calculateMin(const std::vector<double>& values) {
    if (values.empty()) return 0.0;
    return *std::min_element(values.begin(), values.end());
}

double Statistics::calculateMax(const std::vector<double>& values) {
    if (values.empty()) return 0.0;
    return *std::max_element(values.begin(), values.end());
}

} // namespace EmbeddedSim
