#include <iostream>
#include <thread>
#include "ThreadSafeQueue.h"
#include "OrderBook.h"
#include "Server.h"

ThreadSafeQueue<Order> queue;
OrderBook orderBook;

void matchingEngine() {

    while (true) {
        Order order = queue.pop();

        if (order.id == -1)
            break;

        orderBook.addOrder(order);
    }
}

int main() {

    std::thread engine(matchingEngine);

    Server server(queue);

    server.start();   // blocking call

    engine.join();

    return 0;
}