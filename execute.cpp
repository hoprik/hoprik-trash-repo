#include "calculator.h"

#include <iostream>
#include <string>

int main() {
    std::string program;
    std::getline(std::cin, program);

    for (const std::string_view encoded : split_ws(program)) {
        const Instruction instruction = decode(std::string(encoded));
        int input_value = 0;
        if (instruction.command == "IN") {
            input_value = registers[instruction.register_a];
            std::cin >> input_value;
        }
        execute_instruction(instruction, input_value, std::cout);
    }
    return 0;
}
