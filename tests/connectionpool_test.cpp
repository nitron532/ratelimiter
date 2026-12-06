#include "server/connectionpool.h"

int main(){
    std::cout << "Starting connectionpool tests..." << std::endl;
    ConnectionPool cp(3,6);
    std::cout << "Instantiated ConnectionPool" << std::endl;
    return 0;
}