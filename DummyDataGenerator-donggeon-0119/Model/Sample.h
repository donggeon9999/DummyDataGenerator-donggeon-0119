#pragma once

#include <string>

// 반도체 시료(Sample) 모델
struct Sample
{
    std::string id;                 // 시료 ID (예: S-001)
    std::string name;                // 시료명
    double avgProductionTimeMin = 0; // 평균 생산시간 (min/ea)
    double yieldRate = 0;            // 수율 (0.0 ~ 1.0)
    int stock = 0;                   // 현재 재고 수량
};
