#include "calculator.h"

#include <iostream>
#include <limits>
#include <string>
#include <vector>

int main() {
    int command_count;
    std::cin >> command_count;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::vector<std::string> commands;
    for (int i = 0; i < command_count; ++i) {
        std::string line;
        std::getline(std::cin, line);
        commands.push_back(line);
    }

    for (const std::string& command : commands) {
        std::cout << encode(command).raw_command << " ";
    }
    std::cout << "\n";
    return 0;
}
