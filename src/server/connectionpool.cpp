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
    // std::cout << "Thread " << std::this_thread::get_id() << " spawned." << std::endl;
    while(!this->die){
        std::unique_lock<std::mutex> lk(this->cv_mutex);
        // no need to while loop against spurious wakeups, cv.wait handles it
        this->cv.wait(lk, [this] {return this->connection_queue.size() > 0 || this->die;});
        if(this->die && this->connection_queue.size() <= 0){break;} // break before grabbing empty queue.front()
        this->active++;
        // std::cout << "Thread " << std::this_thread::get_id() << " grabbing a connection." << std::endl;
        Connection conn = std::move(this->connection_queue.front());
        this->connection_queue.pop();
        lk.unlock();
        this->cv.notify_one();
        conn();
        this->active--;
        // std::cout << "Thread " << std::this_thread::get_id() << " exiting connection." << std::endl;
    }
    // std::cout << "Thread " << std::this_thread::get_id() << " says: \"" << "AAA im dyinggg\"" << std::endl;
}

int ConnectionPool::enqueue_connection(const Connection& c){
    std::lock_guard<std::mutex> lk(this->cv_mutex);
    if (this->connection_queue.size() >= this->queue_limit){
        return 1; // queue full, connection is dropped
    }
    this->connection_queue.push(c);
    this->cv.notify_one();
    return 0;
}
int ConnectionPool::enqueue_connection(Connection&& c){
    std::lock_guard<std::mutex> lk(this->cv_mutex);
    if (this->connection_queue.size() >= this->queue_limit){
        return 1; // queue full, connection is dropped
    }
    this->connection_queue.push(std::move(c));
    this->cv.notify_one();
    return 0;
}

int ConnectionPool::get_num_active(){
    return this->active.load();
}

int ConnectionPool::get_num_tasks(){
    std::lock_guard<std::mutex> lk(this->cv_mutex);
    return this->connection_queue.size();
}