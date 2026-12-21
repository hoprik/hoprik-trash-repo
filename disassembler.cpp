#include "calculator.h"

#include <iostream>
#include <string>

int main() {
    std::string program;
    std::getline(std::cin, program);

    for (const std::string_view encoded : split_ws(program)) {
        disassemble(decode(std::string(encoded)), std::cout);
    }
    return 0;
}
