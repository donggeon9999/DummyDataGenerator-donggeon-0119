#pragma once

#include "../Repository/Database.h"
#include "../Repository/SampleRepository.h"
#include "../Repository/OrderRepository.h"
#include "../Generator/DummyDataGenerator.h"
#include "../View/ConsoleView.h"

// 메뉴 흐름을 제어하고 Model/Repository/View를 조율하는 Controller 계층.
class AppController
{
public:
    AppController();

    void Run();

private:
    void HandleGenerateSamples();
    void HandleGenerateOrders();
    void HandleGenerateBoth();
    void HandleShowSummary();

    // count건의 시료 Dummy 데이터를 생성하여 DB에 추가하고 결과를 반환한다.
    std::vector<Sample> GenerateAndInsertSamples(int count);

    // count건의 주문 Dummy 데이터를 생성하여 DB에 추가하고 결과를 반환한다.
    // 참조할 시료가 DB에 하나도 없으면 빈 목록을 반환한다.
    std::vector<Order> GenerateAndInsertOrders(int count);

    Database database;
    SampleRepository sampleRepository;
    OrderRepository orderRepository;
    DummyDataGenerator generator;
    ConsoleView view;
};
