#include "DummyDataGenerator.h"

#include <array>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

DummyDataGenerator::DummyDataGenerator()
    : rng(std::random_device{}())
    , sampleNamePool{
        "실리콘 웨이퍼-8인치", "실리콘 웨이퍼-12인치", "GaN 에피택셜-4인치",
        "SiC 파워기판-6인치", "포토레지스트-PR7", "산화막 웨이퍼-SiO2",
        "질화막 웨이퍼-SiN", "본딩 패드 시료", "테스트 다이-TD1", "패키징 기판-FC"
    }
    , customerNamePool{
        "삼성전자 파운드리", "SK하이닉스", "LG이노텍", "DB하이텍",
        "한국나노기술원", "카이스트 반도체연구실", "서울대 소자연구실", "팹리스 벤처스"
    }
{
}

Sample DummyDataGenerator::GenerateSampleContent()
{
    Sample sample;
    sample.name = RandomOf(sampleNamePool);
    sample.avgProductionTimeMin = RandomDouble(0.1, 1.0);
    sample.yieldRate = RandomDouble(0.75, 0.99);
    sample.stock = RandomInt(0, 1000);
    return sample;
}

Order DummyDataGenerator::GenerateOrderContent(const std::vector<std::string>& sampleIds)
{
    Order order;
    if (!sampleIds.empty())
    {
        order.sampleId = RandomOf(sampleIds);
    }
    order.customerName = RandomOf(customerNamePool);
    order.quantity = RandomInt(10, 500);
    order.status = RandomStatus();
    return order;
}

std::string DummyDataGenerator::CurrentDateStamp()
{
    auto now = std::chrono::system_clock::now();
    auto timeT = std::chrono::system_clock::to_time_t(now);
    std::tm localTime{};
#if defined(_WIN32)
    localtime_s(&localTime, &timeT);
#else
    localtime_r(&timeT, &localTime);
#endif

    std::ostringstream oss;
    oss << std::put_time(&localTime, "%Y%m%d");
    return oss.str();
}

std::string DummyDataGenerator::CurrentDateTimeStamp()
{
    auto now = std::chrono::system_clock::now();
    auto timeT = std::chrono::system_clock::to_time_t(now);
    std::tm localTime{};
#if defined(_WIN32)
    localtime_s(&localTime, &timeT);
#else
    localtime_r(&timeT, &localTime);
#endif

    std::ostringstream oss;
    oss << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

int DummyDataGenerator::RandomInt(int minInclusive, int maxInclusive)
{
    std::uniform_int_distribution<int> dist(minInclusive, maxInclusive);
    return dist(rng);
}

double DummyDataGenerator::RandomDouble(double minInclusive, double maxInclusive)
{
    std::uniform_real_distribution<double> dist(minInclusive, maxInclusive);
    return dist(rng);
}

const std::string& DummyDataGenerator::RandomOf(const std::vector<std::string>& pool)
{
    return pool[RandomInt(0, static_cast<int>(pool.size()) - 1)];
}

OrderStatus DummyDataGenerator::RandomStatus()
{
    static const std::array<OrderStatus, 5> statuses{
        OrderStatus::RESERVED, OrderStatus::REJECTED, OrderStatus::PRODUCING,
        OrderStatus::CONFIRMED, OrderStatus::RELEASED
    };
    return statuses[RandomInt(0, static_cast<int>(statuses.size()) - 1)];
}
