#pragma once
#include <memory>
#include <string>
#include "Command.h"
#include "ShopFacade.h"


class AddProductCommand : public Command {
    std::shared_ptr<ShopFacade> facade_;
    int orderId_;
    std::string type_, name_;
    double price_;
    int qty_;
public:
    AddProductCommand(std::shared_ptr<ShopFacade> f, int orderId, std::string t, std::string n, double p, int q)
        : facade_(f), orderId_(orderId), type_(t), name_(n), price_(p), qty_(q) {}
        
    void execute() override { 
        facade_->addProduct(orderId_, type_, name_, price_, qty_); 
    }
};

class CreateOrderCommand : public Command {
    std::shared_ptr<ShopFacade> facade_;
    std::string customer_;
public:
    CreateOrderCommand(std::shared_ptr<ShopFacade> f, std::string c) : facade_(f), customer_(c) {}
    void execute() override { facade_->createOrder(customer_); }
};

class PayOrderCommand : public Command {
    std::shared_ptr<ShopFacade> facade_;
    int orderId_;
public:
    PayOrderCommand(std::shared_ptr<ShopFacade> f, int id) : facade_(f), orderId_(id) {}
    void execute() override { facade_->payOrder(orderId_); }
};


class ShowStatsCommand : public Command {
    std::shared_ptr<ShopFacade> facade_;
public:
    ShowStatsCommand(std::shared_ptr<ShopFacade> f) : facade_(f) {}
    void execute() override { facade_->showStatistics(); }
};

class ShowOrdersCommand : public Command {
    std::shared_ptr<ShopFacade> facade_;
public:
    ShowOrdersCommand(std::shared_ptr<ShopFacade> f) : facade_(f) {}
    void execute() override { facade_->showOrders(); }
};

class CancelOrderCommand : public Command {
    std::shared_ptr<ShopFacade> facade_;
    int orderId_;
public:
    CancelOrderCommand(std::shared_ptr<ShopFacade> f, int id) : facade_(f), orderId_(id) {}
    void execute() override { facade_->cancelOrder(orderId_); }
};

class ShipOrderCommand : public Command {
    std::shared_ptr<ShopFacade> facade_;
    int orderId_;
public:
    ShipOrderCommand(std::shared_ptr<ShopFacade> f, int id) : facade_(f), orderId_(id) {}
    void execute() override { facade_->shipOrder(orderId_); }
};

class RemoveItemCommand : public Command {
    std::shared_ptr<ShopFacade> facade_;
    int orderId_, itemId_;
public:
    RemoveItemCommand(std::shared_ptr<ShopFacade> f, int oid, int iid) : facade_(f), orderId_(oid), itemId_(iid) {}
    void execute() override { facade_->removeItem(orderId_, itemId_); }
};