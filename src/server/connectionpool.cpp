#include "server/connectionpool.h"

ConnectionPool::ConnectionPool(size_t tc, size_t ql){
    this->queue_limit = ql;
    this->thread_count = tc;
    for(size_t i = 0; i < tc; i++){
        this->thread_pool.push_back(std::thread(&ConnectionPool::worker_thread, this));
    }
}

ConnectionPool::~ConnectionPool(){
    {
        std::lock_guard<std::mutex> lk(this->cv_mutex);
        this->die = true;
    }
    this->cv.notify_all();
    for(size_t i = 0; i < this->thread_count; i++){
        this->thread_pool[i].join();
    }
}

void ConnectionPool::worker_thread(){
    std::cout << "Thread " << std::this_thread::get_id() << " spawned." << std::endl;
    while(!this->die){
        std::unique_lock<std::mutex> lk(this->cv_mutex);
        // no need to while loop against spurious wakeups, cv.wait handles it
        this->cv.wait(lk, [&] {return this->connection_queue.size() > 0 || this->die;});
        if(this->die){break;} //drop connections instead of finishing them.
        std::cout << "Thread " << std::this_thread::get_id() << " grabbing a connection." << std::endl;
        Connection conn = this->connection_queue.front();
        this->connection_queue.pop();
        lk.unlock();
        this->cv.notify_one();
        conn();
        std::cout <<  "Thread " << std::this_thread::get_id() << " exiting connection." << std::endl;
    }
}

int ConnectionPool::queue_connection(Connection& c){
    if (this->connection_queue.size() >= this->queue_limit){
        return 1; // queue full
    }
    {
        std::lock_guard<std::mutex> lk(this->cv_mutex);
        this->connection_queue.push(c);
    }
    this->cv.notify_one();
    return 0;
}