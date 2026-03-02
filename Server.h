#ifndef SERVER_H
#define SERVER_H

#include <iostream>
#include <sstream>
#include <thread>
#include <vector>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include "ThreadSafeQueue.h"
#include "Order.h"

class Server {

private:
    int server_fd;
    ThreadSafeQueue<Order>& queue;

    static const int PORT = 9000;

public:
    Server(ThreadSafeQueue<Order>& q) : queue(q) {}

    void start() {

        server_fd = socket(AF_INET, SOCK_STREAM, 0);

        if (server_fd == 0) {
            perror("Socket failed");
            exit(EXIT_FAILURE);
        }

        sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(PORT);

        if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
            perror("Bind failed");
            exit(EXIT_FAILURE);
        }

        if (listen(server_fd, 5) < 0) {
            perror("Listen failed");
            exit(EXIT_FAILURE);
        }

        std::cout << "Server listening on port " << PORT << "\n";

        while (true) {

            int addrlen = sizeof(address);
            int new_socket = accept(server_fd,
                                    (struct sockaddr*)&address,
                                    (socklen_t*)&addrlen);

            std::thread(&Server::handleClient, this, new_socket).detach();
        }
    }

private:

    void handleClient(int socket) {

        char buffer[1024] = {0};

        while (true) {

            int bytes = read(socket, buffer, 1024);

            if (bytes <= 0)
                break;

            std::string msg(buffer);

            Order order = parseOrder(msg);

            queue.push(order);

            memset(buffer, 0, sizeof(buffer));
        }

        close(socket);
    }

    Order parseOrder(const std::string& msg) {

        // Format: BUY 101 10
        std::stringstream ss(msg);

        std::string typeStr;
        double price;
        int qty;

        ss >> typeStr >> price >> qty;

        OrderType type =
            (typeStr == "BUY") ? OrderType::BUY : OrderType::SELL;

        static int idCounter = 1000;

        return Order(idCounter++, type, price, qty);
    }
};

#endif