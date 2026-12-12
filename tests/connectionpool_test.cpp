#include "server/connectionpool.h"

int main(){
    //need to debug why it throws std bad func call. use gdb. rebuild with symbols
    std::cout << "Starting connectionpool tests..." << std::endl;
    ConnectionPool cp(3,6);
    std::cout << "Instantiated ConnectionPool" << std::endl;
    for(int i = 0; i < 3; i++){
        cp.enqueue_connection(Connection(std::string("local domain"), i, [](std::string domain, int port){
            std::cout << "domain: " << domain << " port: " << port << std::endl;
        }));
    }
    while(cp.get_num_active() > 0 && cp.get_num_tasks() > 0){}
    std::cout.flush();
    return 0;
}