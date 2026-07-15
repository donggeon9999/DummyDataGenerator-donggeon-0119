#pragma once

#include <vector>
#include "Database.h"
#include "../Model/Order.h"

// 주문(Order) 테이블에 대한 CRUD 접근 계층.
class OrderRepository
{
public:
    explicit OrderRepository(const Database& database);

    void Insert(const Order& order) const;
    std::vector<Order> FindAll() const;
    int Count() const;

    // 다음에 발급할 주문번호를 "ORD-YYYYMMDD-XXXX" 형식으로 반환한다.
    std::string NextOrderId(const std::string& yyyymmdd) const;

private:
    const Database& database;
};
