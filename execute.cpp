#include <iostream>
#include <string>
#include "helper.h"
 

void execute_instruction(Instrucation inst);

int main() {
    std::string program;
    std::getline(std::cin, program);
    std::vector<std::string_view> split = split_ws(program);
    for (int i = 0; i < split.size(); ++i) {
        execute_instruction(decode(std::string(split[i])));
    }
    return 0;
}

void execute_instruction(Instrucation inst){
    if (inst.command == "MOV"){
        registers[3] = inst.data;
    }
    if (inst.command == "IN"){
        int temp;
        std::cin >> temp;
        registers[inst.registerA] = temp; 
    }
    if (inst.command == "OUT"){
        std::cout << +registers[inst.registerA] << " "; 
    }
    if (inst.command == "ADD"){
        registers[inst.registerA] += registers[inst.registerB];
    }
    if (inst.command == "SUB"){
        registers[inst.registerA] -= registers[inst.registerB];
    }
    if (inst.command == "MUL"){
        registers[inst.registerA] *= registers[inst.registerB];
    }
    if (inst.command == "DIV"){
        if (registers[inst.registerB] == 0){
            std::cout << "you can't divide by zero\n";
            return;
        }
        registers[inst.registerA] /= registers[inst.registerB];
    }
}
