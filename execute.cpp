#include "calculator.h"

#include <iostream>
#include <string>

int main() {
    std::string program;
    std::getline(std::cin, program);

    for (const std::string_view encoded : split_ws(program)) {
        execute_instruction(decode(std::string(encoded)), std::cin, std::cout);
    }
    return 0;
}
