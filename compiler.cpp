
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "helper.h"

Instrucation encode(std::string instruction);
std::bitset<8> encode_hex(Instrucation inst);

int main() {
    std::vector<std::string> commands;
    int count_commands;
    std::cin >> count_commands;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    for (int i = 0; i < count_commands; ++i) {
        std::string line;
        std::getline(std::cin, line);
        commands.push_back(line);
    }

    for (int i = 0; i < count_commands; ++i) {
        std::cout << encode(commands[i]).rawCommand << " ";
    }
    std::cout << "\n";
    return 0;
}

Instrucation encode(std::string instruction){
    std::vector<std::string_view> split = split_ws(instruction);
    if (split[0] == "MOV"){
        Instrucation inst = Instrucation{"MOV", "",0,0,0, parse_int(split[1])};
        inst.bits = encode_hex(inst);
        inst.rawCommand = bits_to_hex(inst.bits);
        return inst;
    }
    if (split[0] == "IN"){
        Instrucation inst = Instrucation{"IN", "",0, reg_from_name(split[1][0]),0, 0};
        inst.bits = encode_hex(inst);
        inst.rawCommand = bits_to_hex(inst.bits);
        return inst;
    }
    if (split[0] == "OUT") {
        Instrucation inst =
            Instrucation{"OUT", "", 0, reg_from_name(split[1][0]), 0, 0};
        inst.bits = encode_hex(inst);
        inst.rawCommand = bits_to_hex(inst.bits);
        return inst;
    }
    if (split[0] == "ADD"){
        Instrucation inst = Instrucation{"ADD", "",0, reg_from_name(split[1][0]),reg_from_name(split[2][0]), 0};
        inst.bits = encode_hex(inst);
        inst.rawCommand = bits_to_hex(inst.bits);
        return inst;
    }
    if (split[0] == "SUB"){
        Instrucation inst = Instrucation{"SUB", "",0, reg_from_name(split[1][0]),reg_from_name(split[2][0]), 0};
        inst.bits = encode_hex(inst);
        inst.rawCommand = bits_to_hex(inst.bits);
        return inst;
    }
    if (split[0] == "MUL"){
        Instrucation inst = Instrucation{"MUL", "",0, reg_from_name(split[1][0]),reg_from_name(split[2][0]), 0};
        inst.bits = encode_hex(inst);
        inst.rawCommand = bits_to_hex(inst.bits);
        return inst;
    }
    if (split[0] == "DIV"){
        Instrucation inst = Instrucation{"DIV", "",0, reg_from_name(split[1][0]),reg_from_name(split[2][0]), 0};
        inst.bits = encode_hex(inst);
        inst.rawCommand = bits_to_hex(inst.bits);
        return inst;
    }
    return Instrucation{};
}


std::bitset<8> encode_hex(Instrucation inst){
    std::bitset<8> bits(0);
    if (inst.command == "MOV"){
        for (int i = 0; i <= 6; ++i)
            bits[i] = (inst.data >> i) & 1;
    }
    if (inst.command == "IN"){
        bits[7] = 1;
        bits[6] = 1;
        bits[2] = 0;
        for (int i = 0; i <= 1; ++i)
            bits[i] = (inst.registerA >> i) & 1;
    }
    if (inst.command == "OUT"){
        bits[7] = 1;
        bits[6] = 1;
        bits[2] = 1;
        for (int i = 0; i <= 1; ++i)
            bits[i] = (inst.registerA >> i) & 1;
    }
    if (inst.command == "ADD"){
        bits[7] = 1;
        bits[5] = 0;
        bits[4] = 0;
        for (int i = 0; i <= 1; ++i)
            bits[i + 2] = (inst.registerA >> i) & 1;
        for (int i = 0; i <= 1; ++i)
            bits[i] = (inst.registerB >> i) & 1;
    }
    if (inst.command == "SUB"){
        bits[7] = 1;
        bits[5] = 0;
        bits[4] = 1;
        for (int i = 0; i <= 1; ++i)
            bits[i + 2] = (inst.registerA >> i) & 1;
        for (int i = 0; i <= 1; ++i)
            bits[i] = (inst.registerB >> i) & 1;
    }
    if (inst.command == "MUL"){
        bits[7] = 1;
        bits[5] = 1;
        bits[4] = 0;
        for (int i = 0; i <= 1; ++i)
            bits[i + 2] = (inst.registerA >> i) & 1;
        for (int i = 0; i <= 1; ++i)
            bits[i] = (inst.registerB) >> i & 1;
    }
    if (inst.command == "DIV"){
        bits[7] = 1;
        bits[5] = 1;
        bits[4] = 1;
        for (int i = 0; i <= 1; ++i)
            bits[i + 2] = (inst.registerA >> i) & 1;
        for (int i = 0; i <= 1; ++i)
            bits[i] = (inst.registerB >> i) & 1;
    }
    return bits;
}
