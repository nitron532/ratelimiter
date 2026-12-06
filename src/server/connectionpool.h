#include <thread>
#include <vector>
#include <queue>
#include <iostream>
#include <string>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

using connection_handler = std::function<void(std::string, int)>;

struct Connection{
    std::string domain;
    int port;
    connection_handler ch;
    void operator()(){ch(domain, port);}
};

class ConnectionPool{
    private:
        size_t thread_count;
        size_t queue_limit;
        std::vector<std::thread> thread_pool;
        std::condition_variable cv;
        std::queue<Connection> connection_queue;
        std::mutex cv_mutex;
        std::atomic<bool> die{false};

        void worker_thread();
    
    public:
        ConnectionPool(size_t tc, size_t ql);

        ~ConnectionPool();

        int queue_connection(Connection& c);
        
};