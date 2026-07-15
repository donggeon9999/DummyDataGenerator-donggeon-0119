#pragma once

#include <string>
#include "OrderStatus.h"

// 시료 주문(Order) 모델
struct Order
{
    std::string orderId;      // 주문번호 (예: ORD-20260416-0001)
    std::string sampleId;     // 주문 대상 시료 ID
    std::string customerName; // 고객명
    int quantity = 0;         // 주문 수량
    OrderStatus status = OrderStatus::RESERVED;
    std::string orderedAt;    // 주문 접수 일시 (YYYY-MM-DD HH:MM:SS)
};
