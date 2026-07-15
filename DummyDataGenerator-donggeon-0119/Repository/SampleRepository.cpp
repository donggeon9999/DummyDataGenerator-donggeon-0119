#include "SampleRepository.h"

#include <iomanip>
#include <sstream>
#include "CsvUtil.h"

SampleRepository::SampleRepository(const Database& database)
    : database(database)
{
}

void SampleRepository::Insert(const Sample& sample) const
{
    CsvUtil::AppendRow(database.SamplesTablePath(), {
        sample.id,
        sample.name,
        std::to_string(sample.avgProductionTimeMin),
        std::to_string(sample.yieldRate),
        std::to_string(sample.stock)
        });
}

std::vector<Sample> SampleRepository::FindAll() const
{
    std::vector<Sample> samples;

    for (const auto& row : CsvUtil::ReadRows(database.SamplesTablePath()))
    {
        if (row.size() < 5)
        {
            continue;
        }

        Sample sample;
        sample.id = row[0];
        sample.name = row[1];
        sample.avgProductionTimeMin = std::stod(row[2]);
        sample.yieldRate = std::stod(row[3]);
        sample.stock = std::stoi(row[4]);
        samples.push_back(sample);
    }

    return samples;
}

int SampleRepository::Count() const
{
    return CsvUtil::CountRows(database.SamplesTablePath());
}

std::string SampleRepository::NextId() const
{
    std::ostringstream oss;
    oss << "S-" << std::setw(3) << std::setfill('0') << (Count() + 1);
    return oss.str();
}
