#pragma once

#include <string>

// 연결된 DB(파일 기반 저장소)를 표현하는 클래스.
// 실제 서비스에서는 SQLite/MySQL 등으로 대체될 수 있는 연결 지점 역할을 한다.
class Database
{
public:
    explicit Database(std::string dataDirectory = "data");

    // DB(데이터 디렉터리) 연결: 디렉터리 및 테이블(csv) 파일이 없으면 생성한다.
    bool Connect();
    bool IsConnected() const { return connected; }

    std::string SamplesTablePath() const;
    std::string OrdersTablePath() const;
    const std::string& DataDirectory() const { return dataDirectory; }

private:
    void EnsureTableExists(const std::string& path, const std::string& header) const;

    std::string dataDirectory;
    bool connected = false;
};
