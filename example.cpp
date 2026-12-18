#include "log.hpp"

using namespace fy;

static Log_handler log;

void foo(){
    log.println("from foo", STATUS::DEBUG);
}

int main(){
    log.println("usefull info", STATUS::INFO);
    log.println("warningggggggggg", STATUS::WARN);
    /*in error case if the executable is on the same dir as src files,
    hes gonna print the exact line in terminal*/
    log.println("CRITICAL ERROR", STATUS::ERROR);
    log.println("check this out", STATUS::DEBUG);
    log.println("unkown", STATUS::UNKNOWN);
    log.println("DEBUG STATS");
    log.set_status(STATUS::ERROR);
    log.println("ERROR STATS");
    foo();
    return 0;
}
