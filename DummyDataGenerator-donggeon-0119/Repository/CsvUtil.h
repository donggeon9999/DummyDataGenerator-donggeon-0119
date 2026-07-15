#pragma once

#include <string>
#include <vector>

// CSV 파일 테이블에 대한 최소한의 읽기/쓰기 유틸리티.
namespace CsvUtil
{
    std::vector<std::string> SplitLine(const std::string& line, char delimiter = ',');

    // 헤더를 제외한 데이터 행만 반환한다.
    std::vector<std::vector<std::string>> ReadRows(const std::string& path);

    void AppendRow(const std::string& path, const std::vector<std::string>& fields);

    int CountRows(const std::string& path);
}
