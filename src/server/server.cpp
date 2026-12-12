#include "server/server.h"
#include <stdlib.h>

Server::Server(int port, size_t num_threads, size_t pool_queue_size):
conn_pool(num_threads, pool_queue_size){
    int opt = 1;
    if(this->sock = socket(AF_INET, SOCK_STREAM, 0) < 0){
        perror("Server failed to create the listening socket");
        exit(EXIT_FAILURE);
    }
    if(setsockopt(this->sock, SOL_SOCKET,  SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))){
        perror("Server failed setsockopt");
        exit(EXIT_FAILURE);
    }
    this->address.sin_family = AF_INET;
    this->address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    this->address.sin_port = htons(port);
    if(bind(this->sock, (sockaddr*) &this->address, this->addrlen) < 0){
        perror("Server failed to bind listening socket");
        exit(EXIT_FAILURE);
    }

}

void Server::conn_task(std::string domain, int fd){

}

void Server::listen_loop(){
    while(true){
        if(listen(this->sock, 1) < 0){
            perror("Server failed to listen on socket");
            exit(EXIT_FAILURE);
        }
        sockaddr* client_addr = nullptr;
        socklen_t client_addr_len = sizeof(client_addr);
        int new_fd = accept(this->sock, client_addr, &client_addr_len);
        std::string str_addr(client_addr->sa_data);
        this->conn_pool.enqueue_connection(Connection(str_addr, new_fd, Server::conn_task));

    }
}