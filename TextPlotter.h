#pragma once
#include <vector>
#include <string>
#include "CandlestickData.h"

class TextPlotter {
public:
    static std::string plotCandlestick(const std::vector<CandlestickData>& data);
    static std::string plotLine(const std::vector<std::pair<std::string, double>>& data);
};