#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include <windows.h>
#include "OrderManager.h"
#include "ShopFacade.h"
#include "Handler.h"
#include "Warehouse.h"
#include "ProductFactory.h"
#include "ConsoleLogger.h"
#include "TextFormatter.h"
#include "LoggingProxy.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "Лабораторная 4\n";
    std::cout << "Введите 'help' для списка доступных команд.\n\n";

    auto manager = std::make_shared<OrderManager>(5);
    auto warehouse = std::make_shared<Warehouse>(100);
    auto factory = std::make_shared<GreenTeaFactory>();

    auto logger = std::make_shared<LoggingProxy>(
        std::make_shared<ConsoleLogger>(std::make_shared<TextFormatter>()),
        std::make_shared<TextFormatter>()
    );

    manager->setLogger(logger);
    warehouse->setLogger(logger);

    auto facade = std::make_shared<ShopFacade>(manager, warehouse, factory, logger);

    auto statsHandler = std::make_shared<ShowStatsHandler>(facade);
    auto payHandler = std::make_shared<PayOrderHandler>(facade);
    auto createHandler = std::make_shared<CreateOrderHandler>(facade);
    auto addHandler = std::make_shared<AddProductHandler>(facade);
    auto showOrdersHandler = std::make_shared<ShowOrdersHandler>(facade);
    auto cancelHandler = std::make_shared<CancelOrderHandler>(facade);
    auto shipHandler = std::make_shared<ShipOrderHandler>(facade);
    auto removeHandler = std::make_shared<RemoveItemHandler>(facade);
    auto setLoggerHandler = std::make_shared<SetLoggerHandler>(facade);
    auto setFormatHandler = std::make_shared<SetFormatHandler>(facade);

    addHandler->setNext(createHandler);
    createHandler->setNext(payHandler);
    payHandler->setNext(cancelHandler);
    cancelHandler->setNext(shipHandler);
    shipHandler->setNext(removeHandler);
    removeHandler->setNext(showOrdersHandler);
    showOrdersHandler->setNext(statsHandler);
    statsHandler->setNext(setLoggerHandler);
    setLoggerHandler->setNext(setFormatHandler);

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        if (line == "exit" || line == "quit") break;

        if (line == "help") {
            std::cout << "\n Доступные команды: \n";
            std::cout << "add product <orderId> <тип> <имя> <цена> <кол-во> - добавить товар\n";
            std::cout << "create order <имя клиента>                        - создать заказ\n";
            std::cout << "pay order <id>                                    - оплатить заказ\n";
            std::cout << "cancel order <id>                                 - отменить заказ\n";
            std::cout << "ship order <id>                                   - отправить заказ\n";
            std::cout << "remove item <orderId> <itemId>                    - удалить товар\n";
            std::cout << "show orders                                       - список заказов\n";
            std::cout << "show statistics                                   - показать статистику\n";
            std::cout << "set_logger <console|file|null>                    - сменить логгер\n";
            std::cout << "set_format <text|json|csv>                        - сменить формат\n";
            std::cout << "exit                                              - выйти\n\n";
            continue;
        }

        std::stringstream ss(line);
        std::string word;
        std::vector<std::string> tokens;
        while (ss >> word) tokens.push_back(word);

        if (!addHandler->handle(tokens)) {
            std::cout << "Ошибка: Неизвестная команда или неверные аргументы.\n";
            std::cout << "Введите 'help', чтобы увидеть список доступных команд.\n";
        }
        std::cout << "\n";
    }

    return 0;
}