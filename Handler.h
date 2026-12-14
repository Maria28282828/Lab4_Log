#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <memory>
#include "Commands.h"

class Handler {
protected:
    std::shared_ptr<Handler> next_;
    std::shared_ptr<ShopFacade> facade_;

public:
    Handler(std::shared_ptr<ShopFacade> f) : facade_(f) {}
    void setNext(std::shared_ptr<Handler> next) { next_ = next; }
    virtual bool handle(const std::vector<std::string>& tokens) = 0;
    virtual ~Handler() = default;
};

class AddProductHandler : public Handler {
public:
    AddProductHandler(std::shared_ptr<ShopFacade> f) : Handler(f) {}
    bool handle(const std::vector<std::string>& t) override {
        if (t.size() >= 6 && t[0] == "add" && t[1] == "product") {
            int orderId = std::stoi(t[2]);      
            std::string type = t[3];
            std::string name = t[4];
            double price = std::stod(t[5]);
            int qty = (t.size() > 6) ? std::stoi(t[6]) : 1;
            auto cmd = std::make_shared<AddProductCommand>(facade_, orderId, type, name, price, qty);
            cmd->execute();
            return true;
        }
        if (next_) return next_->handle(t);
        return false;
    }
};

class CreateOrderHandler : public Handler {
public:
    CreateOrderHandler(std::shared_ptr<ShopFacade> f) : Handler(f) {}
    bool handle(const std::vector<std::string>& t) override {
        if (t.size() >= 3 && t[0] == "create" && t[1] == "order") {
            auto cmd = std::make_shared<CreateOrderCommand>(facade_, t[2]);
            cmd->execute();
            return true;
        }
        if (next_) return next_->handle(t);
        return false;
    }
};

class PayOrderHandler : public Handler {
public:
    PayOrderHandler(std::shared_ptr<ShopFacade> f) : Handler(f) {}
    bool handle(const std::vector<std::string>& t) override {
        if (t.size() >= 3 && t[0] == "pay" && t[1] == "order") {
            auto cmd = std::make_shared<PayOrderCommand>(facade_, std::stoi(t[2]));
            cmd->execute();
            return true;
        }
        if (next_) return next_->handle(t);
        return false;
    }
};

class ShowStatsHandler : public Handler {
public:
    ShowStatsHandler(std::shared_ptr<ShopFacade> f) : Handler(f) {}
    bool handle(const std::vector<std::string>& t) override {
        if (t.size() >= 2 && t[0] == "show" && t[1] == "statistics") {
            auto cmd = std::make_shared<ShowStatsCommand>(facade_);
            cmd->execute();
            return true;
        }
        if (next_) return next_->handle(t);
        return false;
    }
};

class CancelOrderHandler : public Handler {
public:
    CancelOrderHandler(std::shared_ptr<ShopFacade> f) : Handler(f) {}
    bool handle(const std::vector<std::string>& t) override {
        if (t.size() >= 3 && t[0] == "cancel" && t[1] == "order") {
            auto cmd = std::make_shared<CancelOrderCommand>(facade_, std::stoi(t[2]));
            cmd->execute();
            return true;
        }
        if (next_) return next_->handle(t);
        return false;
    }
};

class ShipOrderHandler : public Handler {
public:
    ShipOrderHandler(std::shared_ptr<ShopFacade> f) : Handler(f) {}
    bool handle(const std::vector<std::string>& t) override {
        if (t.size() >= 3 && t[0] == "ship" && t[1] == "order") {
            auto cmd = std::make_shared<ShipOrderCommand>(facade_, std::stoi(t[2]));
            cmd->execute();
            return true;
        }
        if (next_) return next_->handle(t);
        return false;
    }
};

class RemoveItemHandler : public Handler {
public:
    RemoveItemHandler(std::shared_ptr<ShopFacade> f) : Handler(f) {}
    bool handle(const std::vector<std::string>& t) override {
        if (t.size() >= 4 && t[0] == "remove" && t[1] == "item") {
            auto cmd = std::make_shared<RemoveItemCommand>(facade_, std::stoi(t[2]), std::stoi(t[3]));
            cmd->execute();
            return true;
        }
        if (next_) return next_->handle(t);
        return false;
    }
};

class ShowOrdersHandler : public Handler {
public:
    ShowOrdersHandler(std::shared_ptr<ShopFacade> f) : Handler(f) {}
    bool handle(const std::vector<std::string>& t) override {
        if (t.size() >= 2 && t[0] == "show" && t[1] == "orders") {
            auto cmd = std::make_shared<ShowOrdersCommand>(facade_);
            cmd->execute();
            return true;
        }
        if (next_) return next_->handle(t);
        return false;
    }
};

class SetLoggerHandler : public Handler {
public:
    SetLoggerHandler(std::shared_ptr<ShopFacade> f) : Handler(f) {}
    bool handle(const std::vector<std::string>& t) override {
        if (t.size() >= 2 && t[0] == "set_logger") {
            facade_->setLogger(t[1]);
            return true;
        }
        if (next_) return next_->handle(t);
        return false;
    }
};

class SetFormatHandler : public Handler {
public:
    SetFormatHandler(std::shared_ptr<ShopFacade> f) : Handler(f) {}
    bool handle(const std::vector<std::string>& t) override {
        if (t.size() >= 2 && t[0] == "set_format") {
            facade_->setFormat(t[1]);
            return true;
        }
        if (next_) return next_->handle(t);
        return false;
    }
};