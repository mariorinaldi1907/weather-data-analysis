#pragma once
#include <string>
#include <vector>
#include "WeatherEntry.h"
#include "CandlestickData.h"

class WeatherData {
public:
    WeatherData(const std::string& filename);
    std::vector<std::string> getKnownCountries() const;
    std::vector<WeatherEntry> getEntries(const std::string& country, const std::string& startDate, const std::string& endDate) const;
    std::vector<CandlestickData> computeCandlestickData(const std::string& country, const std::string& timeframe) const;

private:
    std::vector<WeatherEntry> entries;
};