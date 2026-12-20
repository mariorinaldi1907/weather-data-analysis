#include "TextPlotter.h"
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <string>
#include <vector>

std::string TextPlotter::plotCandlestick(const std::vector<CandlestickData>& data) {
    if (data.empty()) return "No data to plot.\n";

    std::ostringstream plot;
    double maxHigh = std::max_element(data.begin(), data.end(), [](const CandlestickData& a, const CandlestickData& b) { return a.high < b.high; })->high;
    double minLow = std::min_element(data.begin(), data.end(), [](const CandlestickData& a, const CandlestickData& b) { return a.low < b.low; })->low;

    int plotHeight = 20;
    int plotWidth = data.size() * 5; 

    std::vector<std::string> plotLines(plotHeight, std::string(plotWidth, ' '));

    auto getY = [maxHigh, minLow, plotHeight](double value) {
        return static_cast<int>(round((value - minLow) / (maxHigh - minLow) * (plotHeight - 1)));
    };

    for (size_t i = 0; i < data.size(); ++i) {
        const auto& candle = data[i];
        int x = i * 5 + 2;

        int highY = plotHeight - 1 - getY(candle.high);
        int lowY = plotHeight - 1 - getY(candle.low);
        int openY = plotHeight - 1 - getY(candle.open);
        int closeY = plotHeight - 1 - getY(candle.close);

        for (int y = highY; y <= lowY; ++y) {
            plotLines[y][x] = '|';
        }

        if (openY == closeY) {
            plotLines[openY][x - 1] = '[';
            plotLines[openY][x] = '-';
            plotLines[openY][x + 1] = ']';
        } else {
            plotLines[openY][x - 1] = '[';
            plotLines[openY][x + 1] = ']';
            plotLines[closeY][x - 1] = '[';
            plotLines[closeY][x + 1] = ']';

            for (int y = std::min(openY, closeY) + 1; y < std::max(openY, closeY); ++y) {
                plotLines[y][x - 1] = '[';
                plotLines[y][x + 1] = ']';
            }
        }
    }

    // Add the x-axis with year labels
    std::string xAxis(plotWidth, ' ');
    for (size_t i = 0; i < data.size(); ++i) {
        const auto& candle = data[i];
        std::string year = candle.date.substr(0, 4);
        int x = i * 5 + 1;
        for (size_t j = 0; j < year.size(); ++j) {
            if (x + static_cast<int>(j) < plotWidth) {
                xAxis[x + j] = year[j];
            }
        }
    }
    plotLines.push_back(xAxis);
    for (const auto& line : plotLines) {
        plot << line << "\n";
    }

    return plot.str();
}

std::string TextPlotter::plotLine(const std::vector<std::pair<std::string, double>>& data) {
    if (data.empty()) return "No data to plot.\n";

    std::ostringstream plot;
    double maxVal = std::max_element(data.begin(), data.end(), [](const auto& a, const auto& b) { return a.second < b.second; })->second;
    double minVal = std::min_element(data.begin(), data.end(), [](const auto& a, const auto& b) { return a.second < b.second; })->second;

    plot << std::setw(15) << "Timestamp" << " | " << "Temperature" << " | " << "Value\n";
    plot << std::string(50, '-') << "\n"; 

    for (const auto& entry : data) {
        plot << std::setw(15) << entry.first << " | ";
        int numStars = static_cast<int>((entry.second - minVal) / (maxVal - minVal) * 50); 
        plot << std::string(numStars, '*') << " | " << entry.second << "\n";
    }

    return plot.str();
}