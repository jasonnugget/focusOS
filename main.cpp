#include <iostream>
#include "classes.hpp"

int main() {
    const TaskList taskList;
    const Timer timer;
    bool timerOn = false;

    while (true) {
        std::string command;

        std::cout << "FocusOS > ";

        if (!std::getline(std::cin, command)) {
            break;
        }

        std::cout << command << std::endl;
    }
}