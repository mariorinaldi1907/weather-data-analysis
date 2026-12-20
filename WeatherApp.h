#pragma once
#include <string>
#include <vector>
#include "WeatherData.h"

class WeatherApp {
public:
    WeatherApp();
    void init();

private:
    WeatherData weatherData;

    void printMenu();
    int getUserOption();
    void processUserOption(int userOption);

    void computingDataforCandlestick();
    void createTextPlot();
    void filterAndPlotData();
    void predictAndPlotData();

    std::pair<double, double> linearRegression(const std::vector<std::pair<std::string, double>>& data);
    std::vector<std::pair<std::string, double>> generateFutureData(
        const std::vector<std::pair<std::string, double>>& data, 
        int futureDays, 
        const std::pair<double, double>& coefficients);
};