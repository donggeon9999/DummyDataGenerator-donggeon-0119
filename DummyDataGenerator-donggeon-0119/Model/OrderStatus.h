#pragma once

#include <string>

// 주문 상태 흐름: RESERVED -> (REJECTED | PRODUCING | CONFIRMED) -> RELEASED
enum class OrderStatus
{
    RESERVED,
    REJECTED,
    PRODUCING,
    CONFIRMED,
    RELEASED
};

inline std::string ToString(OrderStatus status)
{
    switch (status)
    {
    case OrderStatus::RESERVED:  return "RESERVED";
    case OrderStatus::REJECTED:  return "REJECTED";
    case OrderStatus::PRODUCING: return "PRODUCING";
    case OrderStatus::CONFIRMED: return "CONFIRMED";
    case OrderStatus::RELEASED:  return "RELEASED";
    }
    return "UNKNOWN";
}

inline OrderStatus OrderStatusFromString(const std::string& text)
{
    if (text == "RESERVED")  return OrderStatus::RESERVED;
    if (text == "REJECTED")  return OrderStatus::REJECTED;
    if (text == "PRODUCING") return OrderStatus::PRODUCING;
    if (text == "CONFIRMED") return OrderStatus::CONFIRMED;
    return OrderStatus::RELEASED;
}
