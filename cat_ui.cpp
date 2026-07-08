#include <iostream>
#include <string>

extern "C" void show_cat_face(const char* level);
extern "C" void show_banner();
extern "C" void show_happy_cat();

void show_banner() {
    std::cout << "\033[1;35m";
    std::cout << "  ____             _   _            _    ____      _ \n ";                                                              
    std::cout << " / ___|  ___ _ __ | |_(_)_ __   ___| |  / ___|__ _| |_  \n" ; 
    std::cout << " \\___ \\ / _ \\ '_ \\| __| | '_ \\ / _ \\ | | |   / _` | __|  \n" ; 
    std::cout << "  ___) |  __/ | | | |_| | | | |  __/ | | |__| (_| | |_  \n" ; 
    std::cout << " |____/ \\___|_| |_|\\__|_|_| |_|\\___|_|  \\____\\__,_|\\__| \n";
    std::cout << "\033[0m";
    std::cout << "🐾 Welcome to Sentinel Cat — System Log Watchdog 🐾\n\n";
}

void show_cat_face(const char* level) {
    std::string color = "\033[1;36m";
    std::string eyes = "o_o";
    std::string mouth = "> ^ <";
    std::string message = "System is stable.";

    std::string lvl(level);
    if (lvl == "WARNING") {
        color = "\033[1;33m";
        eyes = "O_O";
        mouth = "> ~ <";
        message = "⚠️ Warning detected!";
    } else if (lvl == "CRITICAL") {
        color = "\033[1;31m";
        eyes = "x_x";
        mouth = "> . <";
        message = "🚨 Critical threat!";
    }

    std::cout << color << "\n";
    std::cout << "           \\/_\\/           \n";
    std::cout << "          ( " << eyes << " )          \n";
    std::cout << "           " << mouth << "           \n";
    std::cout << "           /| |\\           \n";
    std::cout << "         /_| |_|_\\         \n";
    std::cout << " " << message << "\n";
    std::cout << "\033[0m";
}

void show_happy_cat() {
    std::cout << "\033[1;32m";
    std::cout << "\n😺 Everything looks great!\n";
    std::cout << " /\\_/\\  \n";
    std::cout << "( ^‿^ )  All systems look purr-fect!\n";
    std::cout << " > ^ <  \n";
    std::cout << "\033[0m";
}
