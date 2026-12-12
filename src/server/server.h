#include <netinet/in.h>
#include <sys/socket.h>
#include "server/connectionpool.h"


class Server{
    int port;
    int sock; // listening socket
    sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    ConnectionPool conn_pool;

    public:
        static void conn_task(std::string domain, int socket_fd);
        void listen_loop();
        Server(int port, size_t num_threads, size_t pool_queue_size);
        ~Server();

};