#pragma once

#include <random>
#include <string>
#include <vector>
#include "../Model/Sample.h"
#include "../Model/Order.h"

// 시료/주문 Dummy 데이터의 "내용"(ID 제외)을 무작위로 생성한다.
// ID 발급은 DB 상태를 알아야 하므로 Repository의 책임으로 둔다.
class DummyDataGenerator
{
public:
    DummyDataGenerator();

    // id는 비워둔 채로 나머지 속성만 채운 Sample을 생성한다.
    Sample GenerateSampleContent();

    // id와 orderedAt은 비워둔 채로 나머지 속성만 채운 Order를 생성한다.
    // sampleIds가 비어 있으면 orderId만 임의의 형식으로 채워지고 sampleId는 비게 된다.
    Order GenerateOrderContent(const std::vector<std::string>& sampleIds);

    std::string CurrentDateStamp();       // YYYYMMDD
    std::string CurrentDateTimeStamp();   // YYYY-MM-DD HH:MM:SS

private:
    int RandomInt(int minInclusive, int maxInclusive);
    double RandomDouble(double minInclusive, double maxInclusive);
    const std::string& RandomOf(const std::vector<std::string>& pool);
    OrderStatus RandomStatus();

    std::mt19937 rng;
    std::vector<std::string> sampleNamePool;
    std::vector<std::string> customerNamePool;
};
