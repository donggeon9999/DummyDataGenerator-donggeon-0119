#include "Database.h"

#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

Database::Database(std::string dataDirectory)
    : dataDirectory(std::move(dataDirectory))
{
}

bool Database::Connect()
{
    fs::create_directories(dataDirectory);

    EnsureTableExists(SamplesTablePath(), "id,name,avgProductionTimeMin,yieldRate,stock");
    EnsureTableExists(OrdersTablePath(), "orderId,sampleId,customerName,quantity,status,orderedAt");

    connected = true;
    return connected;
}

std::string Database::SamplesTablePath() const
{
    return (fs::path(dataDirectory) / "samples.csv").string();
}

std::string Database::OrdersTablePath() const
{
    return (fs::path(dataDirectory) / "orders.csv").string();
}

void Database::EnsureTableExists(const std::string& path, const std::string& header) const
{
    if (fs::exists(path))
    {
        return;
    }

    std::ofstream file(path);
    file << header << "\n";
}
