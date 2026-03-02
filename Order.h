#ifndef ORDER_H
#define ORDER_H

#include <chrono>

enum class OrderType {
    BUY,
    SELL
};

struct Order {
    int id;
    OrderType type;
    double price;
    int quantity;
    std::chrono::high_resolution_clock::time_point timestamp;

    Order(int id_, OrderType type_, double price_, int quantity_)
        : id(id_), type(type_), price(price_), quantity(quantity_),
          timestamp(std::chrono::high_resolution_clock::now()) {}
};

#endif