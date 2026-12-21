#pragma once

#include <bitset>
#include <cstdio>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

inline constexpr char register_names[] = {'a', 'b', 'c', 'd'};
inline int registers[4] = {0};

struct Instruction {
    std::string command;
    std::string raw_command;
    std::bitset<8> bits;
    int register_a;
    int register_b;
    int data;
};

inline Instruction decode(std::string hex);
inline Instruction encode(std::string instruction);
inline std::bitset<8> encode_hex(const Instruction& instruction);
inline void execute_instruction(const Instruction& instruction,
                                std::istream& input, std::ostream& output);
inline void disassemble(const Instruction& instruction, std::ostream& output);
inline int reg_from_name(char register_name);
inline std::string bits_to_hex(std::bitset<8> bits);
inline std::vector<std::string_view> split_ws(std::string_view text);
inline int parse_int(std::string_view text) {
    return std::stoi(std::string(text));
}

inline Instruction decode(std::string hex) {
    const unsigned long long num = std::stoull(hex, nullptr, 16);
    const std::bitset<8> bits(num);

    if (!bits[7]) {
        return Instruction{"MOV", hex, bits, 0, 0,
                           static_cast<int>(num & 0b01111111)};
    }

    const int register_a = (num & 0b00001100) >> 2;
    const int register_b = num & 0b00000011;
    if (bits[6]) {
        if (!bits[2]) {
            return Instruction{"IN", hex, bits, register_b, 0, 0};
        }
        return Instruction{"OUT", hex, bits, register_b, 0, 0};
    }

    if (!bits[5]) {
        if (!bits[4]) {
            return Instruction{"ADD", hex, bits, register_a, register_b, 0};
        }
        return Instruction{"SUB", hex, bits, register_a, register_b, 0};
    }
    if (!bits[4]) {
        return Instruction{"MUL", hex, bits, register_a, register_b, 0};
    }
    return Instruction{"DIV", hex, bits, register_a, register_b, 0};
}

inline Instruction encode(std::string instruction) {
    const std::vector<std::string_view> split = split_ws(instruction);
    Instruction result{};
    result.command = std::string(split[0]);

    if (split[0] == "MOV") {
        result.data = parse_int(split[1]);
    } else if (split[0] == "IN" || split[0] == "OUT") {
        result.register_a = reg_from_name(split[1][0]);
    } else if (split[0] == "ADD" || split[0] == "SUB" ||
               split[0] == "MUL" || split[0] == "DIV") {
        result.register_a = reg_from_name(split[1][0]);
        result.register_b = reg_from_name(split[2][0]);
    } else {
        return Instruction{};
    }

    result.bits = encode_hex(result);
    result.raw_command = bits_to_hex(result.bits);
    return result;
}

inline std::bitset<8> encode_hex(const Instruction& instruction) {
    std::bitset<8> bits(0);
    if (instruction.command == "MOV") {
        for (int i = 0; i <= 6; ++i) {
            bits[i] = (instruction.data >> i) & 1;
        }
    } else if (instruction.command == "IN" || instruction.command == "OUT") {
        bits[7] = 1;
        bits[6] = 1;
        bits[2] = instruction.command == "OUT";
        for (int i = 0; i <= 1; ++i) {
            bits[i] = (instruction.register_a >> i) & 1;
        }
    } else {
        bits[7] = 1;
        bits[5] = instruction.command == "MUL" || instruction.command == "DIV";
        bits[4] = instruction.command == "SUB" || instruction.command == "DIV";
        for (int i = 0; i <= 1; ++i) {
            bits[i + 2] = (instruction.register_a >> i) & 1;
            bits[i] = (instruction.register_b >> i) & 1;
        }
    }
    return bits;
}

inline void execute_instruction(const Instruction& instruction,
                                std::istream& input, std::ostream& output) {
    if (instruction.command == "MOV") {
        registers[3] = instruction.data;
    } else if (instruction.command == "IN") {
        input >> registers[instruction.register_a];
    } else if (instruction.command == "OUT") {
        output << registers[instruction.register_a] << "\n";
    } else if (instruction.command == "ADD") {
        registers[instruction.register_a] += registers[instruction.register_b];
    } else if (instruction.command == "SUB") {
        registers[instruction.register_a] -= registers[instruction.register_b];
    } else if (instruction.command == "MUL") {
        registers[instruction.register_a] *= registers[instruction.register_b];
    } else if (instruction.command == "DIV") {
        if (registers[instruction.register_b] == 0) {
            output << "you can't divide by zero\n";
            return;
        }
        registers[instruction.register_a] /= registers[instruction.register_b];
    }
}

inline void disassemble(const Instruction& instruction, std::ostream& output) {
    if (instruction.command == "MOV") {
        output << instruction.command << "\t" << instruction.data << "\n";
    } else if (instruction.command == "IN" || instruction.command == "OUT") {
        output << instruction.command << "\t"
               << register_names[instruction.register_a] << "\n";
    } else if (instruction.command == "ADD" || instruction.command == "SUB" ||
               instruction.command == "MUL" || instruction.command == "DIV") {
        output << instruction.command << "\t"
               << register_names[instruction.register_a] << " "
               << register_names[instruction.register_b] << "\n";
    }
}

inline int reg_from_name(char register_name) {
    for (int i = 0; i < 4; ++i) {
        if (register_names[i] == register_name) {
            return i;
        }
    }
    return 0;
}

inline std::string bits_to_hex(std::bitset<8> bits) {
    char buffer[8];
    std::snprintf(buffer, sizeof(buffer), "0x%02lx", bits.to_ulong());
    return buffer;
}

inline std::vector<std::string_view> split_ws(std::string_view text) {
    std::vector<std::string_view> result;
    size_t pos = 0;
    while (pos < text.size()) {
        const size_t start = text.find_first_not_of(" \t\r\n", pos);
        if (start == std::string_view::npos) {
            break;
        }

        size_t end = text.find_first_of(" \t\r\n", start);
        if (end == std::string_view::npos) {
            end = text.size();
        }
        result.push_back(text.substr(start, end - start));
        pos = end;
    }
    return result;
}
