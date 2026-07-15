#pragma once

#include <string>
#include <vector>
#include "../Model/Sample.h"
#include "../Model/Order.h"

// 콘솔 입출력만 담당하는 View 계층.
class ConsoleView
{
public:
    void PrintMainMenu() const;
    int ReadMenuChoice() const;
    int ReadCount(const std::string& prompt) const;

    void PrintDbStatus(const std::string& dataDirectory) const;
    void PrintSummary(int sampleCount, int orderCount) const;
    void PrintGeneratedSamples(const std::vector<Sample>& samples) const;
    void PrintGeneratedOrders(const std::vector<Order>& orders) const;
    void PrintMessage(const std::string& message) const;
};
