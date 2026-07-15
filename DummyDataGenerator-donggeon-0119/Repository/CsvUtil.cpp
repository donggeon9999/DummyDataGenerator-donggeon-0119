#include "CsvUtil.h"

#include <fstream>
#include <sstream>

namespace CsvUtil
{
    std::vector<std::string> SplitLine(const std::string& line, char delimiter)
    {
        std::vector<std::string> fields;
        std::stringstream stream(line);
        std::string field;

        while (std::getline(stream, field, delimiter))
        {
            fields.push_back(field);
        }

        return fields;
    }

    std::vector<std::vector<std::string>> ReadRows(const std::string& path)
    {
        std::vector<std::vector<std::string>> rows;
        std::ifstream file(path);
        if (!file.is_open())
        {
            return rows;
        }

        std::string line;
        std::getline(file, line); // 헤더 스킵

        while (std::getline(file, line))
        {
            if (line.empty())
            {
                continue;
            }
            rows.push_back(SplitLine(line));
        }

        return rows;
    }

    void AppendRow(const std::string& path, const std::vector<std::string>& fields)
    {
        std::ofstream file(path, std::ios::app);

        for (size_t i = 0; i < fields.size(); ++i)
        {
            file << fields[i];
            if (i + 1 < fields.size())
            {
                file << ",";
            }
        }
        file << "\n";
    }

    int CountRows(const std::string& path)
    {
        return static_cast<int>(ReadRows(path).size());
    }
}
