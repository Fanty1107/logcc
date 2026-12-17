#include "log.hpp"

using namespace fy;
static Log_handler log;
void foo(){
    log.println("from foo", STATUS::DEBUG);
}

int main(){
    log.println("teste", STATUS::INFO);
    log.println("testewarn", STATUS::WARN);
    log.println("penis", STATUS::ERROR);
    log.println("femboy", STATUS::DEBUG);
    foo();
    return 0;
}
