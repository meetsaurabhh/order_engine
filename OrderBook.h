#ifndef ORDER_BOOK_H
#define ORDER_BOOK_H

#include <queue>
#include <vector>
#include <iostream>
#include <chrono>
#include <algorithm>
#include <deque>
#include "Order.h"


// BUY Comparator
// Highest price first
// Earlier timestamp wins if price equal

struct BuyComparator {
    bool operator()(const Order& a, const Order& b) {
        if (a.price == b.price)
            return a.timestamp > b.timestamp;
        return a.price < b.price;
    }
};


// SELL Comparator
// Lowest price first
// Earlier timestamp wins if price equal

struct SellComparator {
    bool operator()(const Order& a, const Order& b) {
        if (a.price == b.price)
            return a.timestamp > b.timestamp;
        return a.price > b.price;
    }
};

class OrderBook {

private:
    std::priority_queue<Order, std::vector<Order>, BuyComparator> buyOrders;
    std::priority_queue<Order, std::vector<Order>, SellComparator> sellOrders;

    std::deque<double> recentTrades;
    const int windowSize = 5;

    void updateSignal(double tradePrice) {

        recentTrades.push_back(tradePrice);

        if (recentTrades.size() > windowSize)
            recentTrades.pop_front();

        if (recentTrades.size() == windowSize) {

            double avg = 0;
            for (double p : recentTrades)
                avg += p;

            avg /= windowSize;

            if (tradePrice > avg)
                std::cout << "Signal: Bullish (Price above moving average)\n";
            else if (tradePrice < avg)
                std::cout << "Signal: Bearish (Price below moving average)\n";
        }
    }

public:

    void addOrder(Order order) {

        if (order.type == OrderType::BUY) {

            while (order.quantity > 0 &&
                   !sellOrders.empty() &&
                   order.price >= sellOrders.top().price) {

                Order topSell = sellOrders.top();
                sellOrders.pop();

                int tradedQty = std::min(order.quantity, topSell.quantity);

                auto now = std::chrono::high_resolution_clock::now();
                auto latency = std::chrono::duration_cast<std::chrono::microseconds>(
                    now - order.timestamp
                ).count();

                std::cout << "Trade executed: BUY "
                          << tradedQty
                          << " @ "
                          << topSell.price
                          << " | Latency: "
                          << latency
                          << " microseconds\n";

                updateSignal(topSell.price);

                order.quantity -= tradedQty;
                topSell.quantity -= tradedQty;

                if (topSell.quantity > 0)
                    sellOrders.push(topSell);
            }

            if (order.quantity > 0)
                buyOrders.push(order);

        } else { // SELL

            while (order.quantity > 0 &&
                   !buyOrders.empty() &&
                   order.price <= buyOrders.top().price) {

                Order topBuy = buyOrders.top();
                buyOrders.pop();

                int tradedQty = std::min(order.quantity, topBuy.quantity);

                auto now = std::chrono::high_resolution_clock::now();
                auto latency = std::chrono::duration_cast<std::chrono::microseconds>(
                    now - order.timestamp
                ).count();

                std::cout << "Trade executed: SELL "
                          << tradedQty
                          << " @ "
                          << topBuy.price
                          << " | Latency: "
                          << latency
                          << " microseconds\n";

                updateSignal(topBuy.price);

                order.quantity -= tradedQty;
                topBuy.quantity -= tradedQty;

                if (topBuy.quantity > 0)
                    buyOrders.push(topBuy);
            }

            if (order.quantity > 0)
                sellOrders.push(order);
        }
    }

    void printBook() {
        std::cout << "Buy Book Size: "
                  << buyOrders.size()
                  << " | Sell Book Size: "
                  << sellOrders.size()
                  << "\n";
    }
};

#endif