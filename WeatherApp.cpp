#include "WeatherApp.h"
#include <iostream>
#include <iomanip>
#include "TextPlotter.h"
#include <algorithm>
#include <vector>
#include <string>
#include <numeric>
#include <limits>
#include <cstdlib>

WeatherApp::WeatherApp() : weatherData("data.csv") {}

void WeatherApp::init() {
    while (true) {
        printMenu();
        int option = getUserOption();
        processUserOption(option);
    }
}

void WeatherApp::printMenu() {
    std::cout << "1. Computing candlestick data info\n";
    std::cout << "2. Creating text-based plot info\n";
    std::cout << "3. Filter info and plot data\n";
    std::cout << "4. Predicting info and plotting data\n";
    std::cout << "5. Clear and Exit \n";
}

int WeatherApp::getUserOption() {
    int option;
    if (!(std::cin >> option)) {
        if (std::cin.eof()) {
            exit(0); // end of input: quit instead of looping forever
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1; // invalid (non-numeric) input
    }
    return option;
}

void WeatherApp::processUserOption(int userOption) {
    switch (userOption) {
        case 1: computingDataforCandlestick(); break;
        case 2: createTextPlot(); break;
        case 3: filterAndPlotData(); break;
        case 4: predictAndPlotData(); break;
        case 5: exit(0);
        default: std::cout << "Not a valid option, please enter 1-5\n";
    }
}

void WeatherApp::computingDataforCandlestick() {
    std::string country, timeframe;

    std::cout << "Enter Country (Options: AT_temperature, BE_temperature, etc.): ";
    std::cin >> country;
    std::cout << "Enter Period (Options: monthly, yearly): ";
    std::cin >> timeframe;

    auto candlestickData = weatherData.computeCandlestickData(country, timeframe);

    if (candlestickData.empty()) {
        std::cout << "No candlestick data found for " << country << " in timeframe " << timeframe << std::endl;
    } else {
        std::cout << std::setw(10) << "Date" << std::setw(10) << "Open" << std::setw(10) << "High"
                  << std::setw(10) << "Low" << std::setw(10) << "Close" << std::endl;
        for (const auto& candle : candlestickData) {
            std::cout << std::setw(10) << candle.date << std::setw(10) << candle.open << std::setw(10) << candle.high
                      << std::setw(10) << candle.low << std::setw(10) << candle.close << std::endl;
        }
    }
}

void WeatherApp::createTextPlot() {
    std::string plotType;
    std::cout << "Enter plot type (Options: candlestick): ";
    std::cin >> plotType;

    if (plotType == "candlestick") {
        std::string country, timeframe;
        std::cout << "Enter country (Options: AT_temperature, BE_temperature, etc.): ";
        std::cin >> country;
        std::cout << "Enter Period (Options: monthly, yearly): ";
        std::cin >> timeframe;

        auto candlestickData = weatherData.computeCandlestickData(country, timeframe);
        if (candlestickData.empty()) {
            std::cout << "No candlestick data found for " << country << " in timeframe " << timeframe << std::endl;
        } else {
            std::string plot = TextPlotter::plotCandlestick(candlestickData);
            std::cout << plot << std::endl;
        }
    } else if (plotType == "line") {
        std::string country, startDate, endDate;
        std::cout << "Enter country (Options: AT_temperature, BE_temperature, etc.): ";
        std::cin >> country;
        std::cout << "(yyyy-mm-dd) Type start date: ";
        std::cin >> startDate;
        std::cout << "(yyyy-mm-dd) Type end date: ";
        std::cin >> endDate;

        auto entries = weatherData.getEntries(country, startDate, endDate);
        if (entries.empty()) {
            std::cout << "No data found for " << country << " between " << startDate << " and " << endDate << std::endl;
        } else {
            std::vector<std::pair<std::string, double>> lineData;
            for (const auto& entry : entries) {
                lineData.emplace_back(entry.timestamp, entry.temperature);
            }
            std::string plot = TextPlotter::plotLine(lineData);
            std::cout << plot << std::endl;
        }
    } else {
        std::cout << "Incorrect plot type" << std::endl;
    }
}

void WeatherApp::filterAndPlotData() {
    std::string country, startDate, endDate;
    double minTemp, maxTemp;

    std::cout << "Enter country (Options: AT_temperature, BE_temperature, etc.): ";
    std::cin >> country;
    std::cout << "(yyyy-mm-dd) Type start date: ";
    std::cin >> startDate;
    std::cout << "(yyyy-mm-dd) Type end date: ";
    std::cin >> endDate;
    std::cout << "Enter minimum temperature: ";
    std::cin >> minTemp;
    std::cout << "Enter maximum temperature: ";
    std::cin >> maxTemp;

    auto entries = weatherData.getEntries(country, startDate, endDate);

    entries.erase(std::remove_if(entries.begin(), entries.end(), [minTemp, maxTemp](const WeatherEntry& entry) {
        return entry.temperature < minTemp || entry.temperature > maxTemp;
    }), entries.end());

    if (entries.empty()) {
        std::cout << "No data was found for this aspect.\n";
    } else {
        std::vector<std::pair<std::string, double>> lineData;
        for (const auto& entry : entries) {
            lineData.emplace_back(entry.timestamp, entry.temperature);
        }
        std::string plot = TextPlotter::plotLine(lineData);
        std::cout << plot << std::endl;
    }
}

std::pair<double, double> WeatherApp::linearRegression(const std::vector<std::pair<std::string, double>>& data) {
    int n = data.size();
    if (n == 0) return {0.0, 0.0};

    std::vector<double> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        x[i] = i;
        y[i] = data[i].second;
    }

    double x_mean = std::accumulate(x.begin(), x.end(), 0.0) / n;
    double y_mean = std::accumulate(y.begin(), y.end(), 0.0) / n;

    double num = 0.0, den = 0.0;
    for (int i = 0; i < n; ++i) {
        num += (x[i] - x_mean) * (y[i] - y_mean);
        den += (x[i] - x_mean) * (x[i] - x_mean);
    }

    double slope = num / den;
    double intercept = y_mean - slope * x_mean;

    return {slope, intercept};
}

std::vector<std::pair<std::string, double>> WeatherApp::generateFutureData(
    const std::vector<std::pair<std::string, double>>& data, 
    int futureDays, 
    const std::pair<double, double>& coefficients) {

    std::vector<std::pair<std::string, double>> futureData = data;

    double slope = coefficients.first;
    double intercept = coefficients.second;

    std::string lastDate = data.back().first;
    std::tm tm = {};
    strptime(lastDate.c_str(), "%Y-%m-%d", &tm);

    for (int i = 1; i <= futureDays; ++i) {
        tm.tm_mday += 1;
        mktime(&tm);
        char buffer[11];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d", &tm);
        double predictedTemp = slope * (data.size() + i) + intercept;
        futureData.emplace_back(buffer, predictedTemp);
    }

    return futureData;
}

void WeatherApp::predictAndPlotData() {
    std::string country, startDate, endDate;
    int futureDays;

    std::cout << "Enter country (Options: AT_temperature, BE_temperature, etc.): ";
    std::cin >> country;
    std::cout << "(yyyy-mm-dd) Type start date: ";
    std::cin >> startDate;
    std::cout << "(yyyy-mm-dd) Type end date: ";
    std::cin >> endDate;
    std::cout << "Type how many days to predict: ";
    std::cin >> futureDays;

    auto entries = weatherData.getEntries(country, startDate, endDate);

    if (entries.empty()) {
        std::cout << "No data was found for this aspect.\n";
    } else {
        std::vector<std::pair<std::string, double>> historicalData;
        for (const auto& entry : entries) {
            historicalData.emplace_back(entry.timestamp, entry.temperature);
        }

        auto coefficients = linearRegression(historicalData);
        auto futureData = generateFutureData(historicalData, futureDays, coefficients);

        std::string plot = TextPlotter::plotLine(futureData);
        std::cout << plot << std::endl;
    }
}