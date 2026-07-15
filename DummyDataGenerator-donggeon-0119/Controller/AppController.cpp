#include "AppController.h"

AppController::AppController()
    : database("data")
    , sampleRepository(database)
    , orderRepository(database)
{
    database.Connect();
}

void AppController::Run()
{
    view.PrintDbStatus(database.DataDirectory());

    bool running = true;
    while (running)
    {
        view.PrintMainMenu();
        switch (view.ReadMenuChoice())
        {
        case 1: HandleGenerateSamples(); break;
        case 2: HandleGenerateOrders(); break;
        case 3: HandleGenerateBoth(); break;
        case 4: HandleShowSummary(); break;
        case 0: running = false; break;
        default: view.PrintMessage("올바른 메뉴 번호를 입력해주세요."); break;
        }
    }

    view.PrintMessage("Dummy 데이터 생성 Tool을 종료합니다.");
}

std::vector<Sample> AppController::GenerateAndInsertSamples(int count)
{
    std::vector<Sample> generated;
    generated.reserve(count);

    for (int i = 0; i < count; ++i)
    {
        Sample sample = generator.GenerateSampleContent();
        sample.id = sampleRepository.NextId();
        sampleRepository.Insert(sample);
        generated.push_back(sample);
    }

    return generated;
}

std::vector<Order> AppController::GenerateAndInsertOrders(int count)
{
    std::vector<Order> generated;

    std::vector<std::string> sampleIds;
    for (const auto& sample : sampleRepository.FindAll())
    {
        sampleIds.push_back(sample.id);
    }

    if (sampleIds.empty())
    {
        return generated;
    }

    generated.reserve(count);
    const std::string dateStamp = generator.CurrentDateStamp();

    for (int i = 0; i < count; ++i)
    {
        Order order = generator.GenerateOrderContent(sampleIds);
        order.orderId = orderRepository.NextOrderId(dateStamp);
        order.orderedAt = generator.CurrentDateTimeStamp();
        orderRepository.Insert(order);
        generated.push_back(order);
    }

    return generated;
}

void AppController::HandleGenerateSamples()
{
    int count = view.ReadCount("생성할 시료 Dummy 데이터 개수 > ");
    if (count <= 0)
    {
        view.PrintMessage("1개 이상의 개수를 입력해주세요.");
        return;
    }

    auto samples = GenerateAndInsertSamples(count);
    view.PrintGeneratedSamples(samples);
    view.PrintMessage("시료 Dummy 데이터가 DB에 추가되었습니다.");
}

void AppController::HandleGenerateOrders()
{
    int count = view.ReadCount("생성할 주문 Dummy 데이터 개수 > ");
    if (count <= 0)
    {
        view.PrintMessage("1개 이상의 개수를 입력해주세요.");
        return;
    }

    auto orders = GenerateAndInsertOrders(count);
    if (orders.empty())
    {
        view.PrintMessage("등록된 시료가 없어 주문을 생성할 수 없습니다. 먼저 시료를 생성해주세요.");
        return;
    }

    view.PrintGeneratedOrders(orders);
    view.PrintMessage("주문 Dummy 데이터가 DB에 추가되었습니다.");
}

void AppController::HandleGenerateBoth()
{
    int sampleCount = view.ReadCount("생성할 시료 Dummy 데이터 개수 > ");
    int orderCount = view.ReadCount("생성할 주문 Dummy 데이터 개수 > ");

    if (sampleCount > 0)
    {
        auto samples = GenerateAndInsertSamples(sampleCount);
        view.PrintGeneratedSamples(samples);
    }

    if (orderCount > 0)
    {
        auto orders = GenerateAndInsertOrders(orderCount);
        if (orders.empty())
        {
            view.PrintMessage("등록된 시료가 없어 주문을 생성할 수 없습니다.");
        }
        else
        {
            view.PrintGeneratedOrders(orders);
        }
    }

    view.PrintMessage("Dummy 데이터 일괄 생성이 DB에 반영되었습니다.");
}

void AppController::HandleShowSummary()
{
    view.PrintSummary(sampleRepository.Count(), orderRepository.Count());
}
