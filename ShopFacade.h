#pragma once
#include <iostream>
#include <memory>
#include <string>
#include "OrderManager.h"
#include "ProductFactory.h"
#include "Warehouse.h"
#include "ILogger.h"
#include "ConsoleLogger.h"
#include "FileLogger.h"
#include "NullLogger.h"
#include "TextFormatter.h"
#include "JsonFormatter.h"
#include "CsvFormatter.h"
#include "LoggingProxy.h"
#include "FormatterFactory.h"

class ShopFacade {
private:
    std::shared_ptr<OrderManager> orderManager_;
    std::shared_ptr<Warehouse> warehouse_;
    std::shared_ptr<ProductFactory> factory_;
    std::shared_ptr<LoggingProxy> loggerProxy_;

public:
    ShopFacade(std::shared_ptr<OrderManager> manager, std::shared_ptr<Warehouse> warehouse, std::shared_ptr<ProductFactory> factory, std::shared_ptr<LoggingProxy> logger) 
        : orderManager_(manager), warehouse_(warehouse), factory_(factory), loggerProxy_(logger) {}

    void setLogger(const std::string& type) {
        if (type == "console") {
            loggerProxy_->setLogger(std::make_shared<ConsoleLogger>(std::make_shared<TextFormatter>()));
        } else if (type == "file") {
            loggerProxy_->setLogger(std::make_shared<FileLogger>("logs.txt", std::make_shared<TextFormatter>()));
        } else if (type == "null") {
            loggerProxy_->setLogger(std::make_shared<NullLogger>());
        }
        std::cout << "Логгер изменен на: " << type << "\n";
    }

    void setFormat(const std::string& type) {
    loggerProxy_->setFormatter(FormatterFactory::createFormatter(type));
    std::cout << "Формат изменен на: " << type << "\n";
}

    void addProduct(int orderId, const std::string& type, const std::string& name, double price, int quantity) {
        auto order = orderManager_->findOrderById(orderId);
        if (!order) {
            std::cout << "Ошибка Заказ с ID " << orderId << " не найден!\n";
            return;
        }
        auto item = factory_->createProduct(0, name, price, quantity, 0.1);
        std::shared_ptr<Product> sharedItem = std::move(item);
        order->addItem(sharedItem);
        int newItemId = order->getItems().back()->getId();
        std::cout << "Фасад Товар '" << name << "' добавлен в заказ ID " << orderId 
                  << ". ID строки: " << newItemId 
                  << ". Цена: " << price << ", Кол-во: " << quantity << "\n";
        loggerProxy_->log(LogEvent("INFO", "USER", "add product " + name));
    }

    void createOrder(const std::string& customer) {
        try {
            auto order = orderManager_->createOrder(customer);
            std::cout << "Фасад Заказ для '" << customer << "' создан. ID: " << order->getId() << "\n";
            loggerProxy_->log(LogEvent("INFO", "USER", "create order " + customer));
        } catch (const std::exception& e) {
            std::cerr << "Ошибка " << e.what() << "\n";
            loggerProxy_->log(LogEvent("ERROR", "ORDER", e.what()));
        }
    }

    void payOrder(int orderId) {
        std::cout << "Фасад Оплата заказа ID: " << orderId << "...\n";
        auto order = orderManager_->findOrderById(orderId);
        if (!order) { std::cout << "Ошибка Заказ не найден!\n"; return; }
        if (order->getStatus() == OrderStatus::Cancelled) { std::cout << "Ошибка Нельзя оплатить отмененный заказ!\n"; return; }
        if (order->getStatus() == OrderStatus::Delivered) { std::cout << "Ошибка Заказ уже доставлен!\n"; return; }
        if (order->getStatus() == OrderStatus::Paid) { std::cout << "Фасад Заказ уже оплачен.\n"; return; }
        order->setStatus(OrderStatus::Paid);
        std::cout << "Фасад Заказ ID " << orderId << " успешно оплачен!\n";
        loggerProxy_->log(LogEvent("INFO", "ORDER", "order #" + std::to_string(orderId) + " paid"));
    }

    void cancelOrder(int orderId) {
        auto order = orderManager_->findOrderById(orderId);
        if (!order) { std::cout << "Ошибка Заказ не найден!\n"; return; }
        if (order->getStatus() == OrderStatus::Delivered || order->getStatus() == OrderStatus::Cancelled) {
            std::cout << "Ошибка Нельзя отменить доставленный или уже отмененный заказ.\n"; return;
        }
        order->setStatus(OrderStatus::Cancelled);
        std::cout << "Фасад Заказ ID " << orderId << " отменен.\n";
        loggerProxy_->log(LogEvent("WARNING", "ORDER", "order #" + std::to_string(orderId) + " cancelled"));
    }

    void shipOrder(int orderId) {
        auto order = orderManager_->findOrderById(orderId);
        if (!order) { std::cout << "Ошибка! Заказ не найден!\n"; return; }
        if (order->getStatus() != OrderStatus::Paid) { std::cout << "Ошибка! Сначала оплатите заказ!\n"; return; }
        order->setStatus(OrderStatus::Shipped);
        std::cout << "Фасад Заказ ID " << orderId << " отправлен!\n";
        loggerProxy_->log(LogEvent("INFO", "ORDER", "order #" + std::to_string(orderId) + " shipped"));
    }

    void removeItem(int orderId, int itemId) {
        auto order = orderManager_->findOrderById(orderId);
        if (!order) { std::cout << "Ошибка! Заказ не найден!\n"; return; }
        order->removeItem(itemId);
        std::cout << "Фасад Товар ID " << itemId << " удален из заказа " << orderId << ".\n";
        loggerProxy_->log(LogEvent("WARNING", "ORDER", "item " + std::to_string(itemId) + " removed from order " + std::to_string(orderId)));
    }

    void showStatistics() {
        std::cout << "Статистика \n";
        std::cout << "Выручка: " << orderManager_->getTurnover() << " руб.\n";
        std::cout << "Клиентов: " << orderManager_->getCustomerCount() << "\n";
    }

    void showOrders() {
        std::cout << "Список заказов \n";
        auto allOrders = orderManager_->getAllOrders();
        if (allOrders.empty()) { std::cout << "Заказов пока нет.\n"; return; }
        for (const auto& order : allOrders) {
            std::string statusStr;
            switch(order->getStatus()) {
                case OrderStatus::Pending: statusStr = "Ожидает"; break;
                case OrderStatus::Paid: statusStr = "Оплачен"; break;
                case OrderStatus::Shipped: statusStr = "Отправлен"; break;
                case OrderStatus::Delivered: statusStr = "Доставлен"; break;
                case OrderStatus::Cancelled: statusStr = "Отменен"; break;
            }
            std::cout << "Заказ ID: " << order->getId() << " Клиент: " << order->getCustomer() 
                      << " Статус: " << statusStr << " Сумма: " << order->getTotalPrice() << " руб.\n";
            for (const auto& item : order->getItems()) {
                std::cout << "   Товар ID: " << item->getId() << " Кол-во: " << item->getQuantity().getValue() 
                          << " Цена: " << item->getPrice().getValue() << "\n";
            }
        }
    }
};