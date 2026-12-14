#pragma once
#include <vector>
#include <memory>
#include <string>
#include <set>
#include <stdexcept>
#include "Order.h"
#include "IObserver.h"
#include "ILogger.h"

class OrderManager : public IObserver {
private:
    std::vector<std::shared_ptr<Order>> orders_; 
    std::set<std::string> customers_;            
    double turnover_;                            
    int maxActiveOrders_;                        
    int nextOrderId_;                            
    std::shared_ptr<ILogger> logger_;

public:
    OrderManager(int maxActiveOrders) 
        : turnover_(0.0), maxActiveOrders_(maxActiveOrders), nextOrderId_(1) {}

    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = logger; }

    std::shared_ptr<Order> createOrder(const std::string& customer) {
        int activeCount = 0;
        for (const auto& order : orders_) {
            if (order->getStatus() != OrderStatus::Delivered && 
                order->getStatus() != OrderStatus::Cancelled) {
                activeCount++;
            }
        }
        if (activeCount >= maxActiveOrders_) {
            if (logger_) logger_->log(LogEvent("ERROR", "ORDER", "Max active orders reached!"));
            throw std::runtime_error("Достигнут лимит активных заказов!");
        }
        auto newOrder = std::make_shared<Order>(nextOrderId_++, customer);
        orders_.push_back(newOrder);
        customers_.insert(customer); 
        newOrder->subscribe(this);
        if (logger_) logger_->log(LogEvent("INFO", "ORDER", "Order created for " + customer));
        return newOrder;
    }

    double getTurnover() const { return turnover_; }
    int getCustomerCount() const { return customers_.size(); }
    const std::vector<std::shared_ptr<Order>>& getAllOrders() const { return orders_; }

    std::shared_ptr<Order> findOrderById(int id) {
        for (auto& order : orders_) {
            if (order->getId() == id) return order;
        }
        return nullptr;
    }

    void onOrderEvent(const OrderEvent& event) override {
        if (event.newStatus == OrderStatus::Paid && event.oldStatus != OrderStatus::Paid) {
            for (const auto& order : orders_) {
                if (order->getId() == event.orderId) {
                    turnover_ += order->getTotalPrice();
                    if (logger_) logger_->log(LogEvent("INFO", "ORDER", "Order #" + std::to_string(event.orderId) + " paid"));
                    break;
                }
            }
        }
        else if (event.newStatus == OrderStatus::Cancelled && event.oldStatus == OrderStatus::Paid) {
            for (const auto& order : orders_) {
                if (order->getId() == event.orderId) {
                    turnover_ -= order->getTotalPrice();
                    if (logger_) logger_->log(LogEvent("WARNING", "ORDER", "Order #" + std::to_string(event.orderId) + " cancelled"));
                    break;
                }
            }
        }
    }
};