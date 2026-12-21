#include <iostream>
#include <limits>
#include <string>
#include "helper.h"

void disassembler(Instrucation inst); 

int main() {
    std::string program;
    std::getline(std::cin, program);
    std::vector<std::string_view> split = split_ws(program);
    for (int i = 0; i < split.size(); ++i) {
        disassembler(decode(std::string(split[i])));
    }
    return 0;
}

void disassembler(Instrucation inst){
    if (inst.command == "MOV"){
        std::cout << inst.command << "\t" << inst.data << "\n";
    }
    if (inst.command == "IN" || inst.command == "OUT"){
        std::cout << inst.command << "\t" << register_names[inst.registerA] << "\n";
    }
    if (inst.command == "ADD" || inst.command == "SUB" ||
        inst.command == "MUL" || inst.command == "DIV") {
        std::cout << inst.command << "\t" << register_names[inst.registerA] << " "
                << register_names[inst.registerB] << "\n";
    }
}