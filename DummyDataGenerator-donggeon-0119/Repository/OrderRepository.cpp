#include "OrderRepository.h"

#include <iomanip>
#include <sstream>
#include "CsvUtil.h"

OrderRepository::OrderRepository(const Database& database)
    : database(database)
{
}

void OrderRepository::Insert(const Order& order) const
{
    CsvUtil::AppendRow(database.OrdersTablePath(), {
        order.orderId,
        order.sampleId,
        order.customerName,
        std::to_string(order.quantity),
        ToString(order.status),
        order.orderedAt
        });
}

std::vector<Order> OrderRepository::FindAll() const
{
    std::vector<Order> orders;

    for (const auto& row : CsvUtil::ReadRows(database.OrdersTablePath()))
    {
        if (row.size() < 6)
        {
            continue;
        }

        Order order;
        order.orderId = row[0];
        order.sampleId = row[1];
        order.customerName = row[2];
        order.quantity = std::stoi(row[3]);
        order.status = OrderStatusFromString(row[4]);
        order.orderedAt = row[5];
        orders.push_back(order);
    }

    return orders;
}

int OrderRepository::Count() const
{
    return CsvUtil::CountRows(database.OrdersTablePath());
}

std::string OrderRepository::NextOrderId(const std::string& yyyymmdd) const
{
    std::ostringstream oss;
    oss << "ORD-" << yyyymmdd << "-" << std::setw(4) << std::setfill('0') << (Count() + 1);
    return oss.str();
}
