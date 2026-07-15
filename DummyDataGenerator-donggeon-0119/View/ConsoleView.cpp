#include "ConsoleView.h"

#include <iomanip>
#include <iostream>
#include <limits>

void ConsoleView::PrintMainMenu() const
{
    std::cout << "\n==============================================\n";
    std::cout << " 반도체 시료 Dummy 데이터 생성 Tool\n";
    std::cout << "==============================================\n";
    std::cout << " [1] 시료(Sample) Dummy 데이터 생성\n";
    std::cout << " [2] 주문(Order) Dummy 데이터 생성\n";
    std::cout << " [3] 시료 + 주문 일괄 생성\n";
    std::cout << " [4] 현재 DB 데이터 현황 확인\n";
    std::cout << " [0] 종료\n";
    std::cout << "----------------------------------------------\n";
    std::cout << " 선택 > ";
}

int ConsoleView::ReadMenuChoice() const
{
    int choice = -1;
    if (!(std::cin >> choice))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    return choice;
}

int ConsoleView::ReadCount(const std::string& prompt) const
{
    std::cout << prompt;
    int count = 0;
    if (!(std::cin >> count) || count < 0)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return 0;
    }
    return count;
}

void ConsoleView::PrintDbStatus(const std::string& dataDirectory) const
{
    std::cout << "\nDB 연결 완료 (저장 위치: " << dataDirectory << ")\n";
}

void ConsoleView::PrintSummary(int sampleCount, int orderCount) const
{
    std::cout << "\n[DB 현황]\n";
    std::cout << "  등록 시료 수 : " << sampleCount << "종\n";
    std::cout << "  전체 주문 수 : " << orderCount << "건\n";
}

void ConsoleView::PrintGeneratedSamples(const std::vector<Sample>& samples) const
{
    std::cout << "\n생성된 시료 Dummy 데이터 (" << samples.size() << "건)\n";
    std::cout << std::left
        << std::setw(8) << "ID"
        << std::setw(22) << "이름"
        << std::setw(14) << "평균생산시간"
        << std::setw(8) << "수율"
        << std::setw(8) << "재고" << "\n";

    for (const auto& sample : samples)
    {
        std::cout << std::left
            << std::setw(8) << sample.id
            << std::setw(22) << sample.name
            << std::setw(14) << sample.avgProductionTimeMin
            << std::setw(8) << sample.yieldRate
            << std::setw(8) << sample.stock << "\n";
    }
}

void ConsoleView::PrintGeneratedOrders(const std::vector<Order>& orders) const
{
    std::cout << "\n생성된 주문 Dummy 데이터 (" << orders.size() << "건)\n";
    std::cout << std::left
        << std::setw(20) << "주문번호"
        << std::setw(8) << "시료ID"
        << std::setw(18) << "고객명"
        << std::setw(8) << "수량"
        << std::setw(12) << "상태" << "\n";

    for (const auto& order : orders)
    {
        std::cout << std::left
            << std::setw(20) << order.orderId
            << std::setw(8) << order.sampleId
            << std::setw(18) << order.customerName
            << std::setw(8) << order.quantity
            << std::setw(12) << ToString(order.status) << "\n";
    }
}

void ConsoleView::PrintMessage(const std::string& message) const
{
    std::cout << "\n" << message << "\n";
}
