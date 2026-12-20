#include "WeatherData.h"
#include "CSVReader.h"
#include <algorithm>
#include <map>
#include <iostream>

WeatherData::WeatherData(const std::string& filename) {
    // Reading the  CSV data
    std::vector<std::vector<std::string>> csvData = CSVReader::readCSV(filename);
    for (size_t i = 1; i < csvData.size(); ++i) { 
        std::string timestamp = csvData[i][0]; 
        for (size_t j = 1; j < csvData[i].size(); ++j) {
            std::string country = csvData[0][j]; 
            double temperature = std::stod(csvData[i][j]);
            entries.emplace_back(timestamp, country, temperature);
        }
    }
}

std::vector<std::string> WeatherData::getKnownCountries() const {
    std::vector<std::string> countries;
    for (const auto& entry : entries) {
        if (std::find(countries.begin(), countries.end(), entry.country) == countries.end()) {
            countries.push_back(entry.country);
        }
    }

    return countries;
}

std::vector<WeatherEntry> WeatherData::getEntries(const std::string& country, const std::string& startDate, const std::string& endDate) const {
    std::vector<WeatherEntry> filteredEntries;
    for (const auto& entry : entries) {
        if (entry.country == country && entry.timestamp >= startDate && entry.timestamp <= endDate) {
            filteredEntries.push_back(entry);
        }
    }

    return filteredEntries;
}

std::vector<CandlestickData> WeatherData::computeCandlestickData(const std::string& country, const std::string& timeframe) const {
    std::vector<CandlestickData> candlestickData;
    // Filter entries by country
    std::vector<WeatherEntry> filteredEntries;
    for (const auto& entry : entries) {
        if (entry.country == country) {
            filteredEntries.push_back(entry);
        }
    }
    std::sort(filteredEntries.begin(), filteredEntries.end(),
              [](const WeatherEntry& a, const WeatherEntry& b) {
                  return a.timestamp < b.timestamp;
              });

    if (timeframe == "yearly") {
        // Mapping to store yearly averages, highs, and lows
        std::map<std::string, double> yearlyAverages;
        std::map<std::string, double> yearlyHighs;
        std::map<std::string, double> yearlyLows;
        std::string currentYear;
        double sum = 0.0;
        double high = std::numeric_limits<double>::lowest();
        double low = std::numeric_limits<double>::max();
        int count = 0;

        for (const auto& entry : filteredEntries) {
            std::string year = entry.timestamp.substr(0, 4);
            if (currentYear.empty()) {
                currentYear = year;
            }
            if (year != currentYear) {
                // Calculate averages, high, and low for the previous year
                double average = sum / count;
                yearlyAverages[currentYear] = average;
                yearlyHighs[currentYear] = high;
                yearlyLows[currentYear] = low;

                currentYear = year;
                sum = 0.0;
                high = std::numeric_limits<double>::lowest();
                low = std::numeric_limits<double>::max();
                count = 0;
            }
            sum += entry.temperature;
            if (entry.temperature > high) {
                high = entry.temperature;
            }
            if (entry.temperature < low) {
                low = entry.temperature;
            }
            ++count;
        }
        if (count > 0) {
            double average = sum / count;
            yearlyAverages[currentYear] = average;
            yearlyHighs[currentYear] = high;
            yearlyLows[currentYear] = low;
        }

        std::string previousYear;
        for (const auto& pair : yearlyAverages) {
            std::string year = pair.first;
            double average = pair.second;
            double yearHigh = yearlyHighs[year];
            double yearLow = yearlyLows[year];

            double open = 0.0;
            if (!previousYear.empty()) {
                open = yearlyAverages[previousYear];
            }

            candlestickData.emplace_back(year, open, yearHigh, yearLow, average);

            previousYear = year;
        }
    } else if (timeframe == "monthly") {

        std::map<std::string, double> monthlyAverages;
        std::map<std::string, double> monthlyHighs;
        std::map<std::string, double> monthlyLows;
        std::string currentMonth;
        double sum = 0.0;
        double high = std::numeric_limits<double>::lowest();
        double low = std::numeric_limits<double>::max();
        int count = 0;

        for (const auto& entry : filteredEntries) {
            std::string month = entry.timestamp.substr(0, 7);

            if (currentMonth.empty()) {
                currentMonth = month;
            }

            if (month != currentMonth) {
                double average = sum / count;
                monthlyAverages[currentMonth] = average;
                monthlyHighs[currentMonth] = high;
                monthlyLows[currentMonth] = low;

                currentMonth = month;
                sum = 0.0;
                high = std::numeric_limits<double>::lowest();
                low = std::numeric_limits<double>::max();
                count = 0;
            }

            sum += entry.temperature;
            if (entry.temperature > high) {
                high = entry.temperature;
            }
            if (entry.temperature < low) {
                low = entry.temperature;
            }
            ++count;
        }

        // Calculate averages, high, and low for the last month in the loop
        if (count > 0) {
            double average = sum / count;
            monthlyAverages[currentMonth] = average;
            monthlyHighs[currentMonth] = high;
            monthlyLows[currentMonth] = low;
        }

        // Create CandlestickData objects with monthly averages, highs, and lows
        std::string previousMonth; 

        for (const auto& pair : monthlyAverages) {
            std::string month = pair.first;
            double average = pair.second;
            double monthHigh = monthlyHighs[month];
            double monthLow = monthlyLows[month];

            double open = 0.0;
            if (!previousMonth.empty()) {
                open = monthlyAverages[previousMonth];
            }
            candlestickData.emplace_back(month, open, monthHigh, monthLow, average);

            previousMonth = month;
        }
    }
    return candlestickData;
}