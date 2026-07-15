#pragma once

#include <vector>
#include "Database.h"
#include "../Model/Sample.h"

// 시료(Sample) 테이블에 대한 CRUD 접근 계층.
class SampleRepository
{
public:
    explicit SampleRepository(const Database& database);

    void Insert(const Sample& sample) const;
    std::vector<Sample> FindAll() const;
    int Count() const;

    // 다음에 발급할 시료 ID를 "S-001" 형식으로 반환한다.
    std::string NextId() const;

private:
    const Database& database;
};
