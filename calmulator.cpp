#include <bitset>
#include <iostream>
#include <string>
#include <string_view>
#include <limits>
#include <vector>

const char register_names[] = {'a', 'b', 'c', 'd'};
int registers[4] = {0};

struct Instrucation {
    std::string command;
    std::string rawCommand;
    std::bitset<8> bits;
    int registerA;
    int registerB;
    int data;
};

Instrucation decode(std::string hex);
Instrucation encode(std::string instruction);
std::bitset<8>  encode_hex(Instrucation inst);
void execute_instruction(Instrucation inst);
void disassembler(Instrucation inst);
int reg_from_name(char register_name);
std::string bits_to_hex(std::bitset<8> bits);
std::vector<std::string_view> split_ws(std::string_view s);
int parse_int(std::string_view view) {return std::stoi(std::string(view));}


int main() {
    std::string mode_t;
    std::cin >> mode_t;
    if (mode_t == "execute"){
        std::string program;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, program);
        std::vector<std::string_view> split = split_ws(program);
        for (int i = 0; i < split.size(); ++i) {
            execute_instruction(decode(std::string(split[i])));
        }
    }
    if (mode_t == "disassembler"){
        std::string program;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, program);
        std::vector<std::string_view> split = split_ws(program);
        for (int i = 0; i < split.size(); ++i) {
            disassembler(decode(std::string(split[i])));
        }
    }

    if (mode_t == "compiler"){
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
    }

    return 0;
}

Instrucation decode(std::string hex) {
    unsigned long long num = std::stoull(hex, nullptr, 16);

    std::bitset<8> bits(num);

    if (bits[7] == 0) {
    return Instrucation{"MOV", hex, bits,
                        0,       0,   static_cast<int>(num & 0b01111111)};
    }

    int register_1 = (num & 0b00001100) >> 2;
    int register_2 = num & 0b00000011;
    if (bits[7] == 1) {
    if (bits[6] == 1) {
        if (bits[2] == 0) {
        return Instrucation{"IN", hex, bits, register_2, 0, 0};
        } else {
        return Instrucation{"OUT", hex, bits, register_2, 0, 0};
        }
    } else {
        if (bits[5] == 0) {
        if (bits[4] == 0) {
            return Instrucation{"ADD", hex, bits, register_1, register_2, 0};
        } else {
            return Instrucation{"SUB", hex, bits, register_1, register_2, 0};
        }
        } else {
        if (bits[4] == 0) {
            return Instrucation{"MUL", hex, bits, register_1, register_2, 0};
        } else {
            return Instrucation{"DIV", hex, bits, register_1, register_2, 0};
        }
        }
    }
    }

    return Instrucation{"", hex, bits, 0,0,0};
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

void execute_instruction(Instrucation inst){
    if (inst.command == "MOV"){
        registers[3] = inst.data;
    }
    if (inst.command == "IN"){
        std::cin >> registers[inst.registerA];
    }
    if (inst.command == "OUT"){
        std::cout << registers[inst.registerA] << "\n";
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

int reg_from_name(char register_name){
    for (int i = 0; i < 4; ++i)
        if (register_names[i] == register_name) return i;
    return 0;
}

std::string bits_to_hex(std::bitset<8> bits) {
    char buf[8];
    std::snprintf(buf, sizeof(buf), "0x%02lx", bits.to_ulong());
    return buf;
}

std::vector<std::string_view> split_ws(std::string_view s) {
    std::vector<std::string_view> result;
    size_t pos = 0;
    while (pos < s.size()) {
        size_t start = s.find_first_not_of(" \t\r\n", pos);
        if (start == std::string_view::npos) break;

        size_t end = s.find_first_of(" \t\r\n", start);
        if (end == std::string_view::npos) end = s.size();

        result.push_back(s.substr(start, end - start));
        pos = end;
    }
    return result;
}
