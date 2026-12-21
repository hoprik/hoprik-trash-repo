#include <string>
#include <bitset>
#include <vector>

const char register_names[] = {'a', 'b', 'c', 'd'};
unsigned char registers[4] = {0};

struct Instrucation {
    std::string command;
    std::string rawCommand;
    std::bitset<8> bits;
    int registerA;
    int registerB;
    int data;
};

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

int reg_from_name(char register_name){
    for (int i = 0; i < 4; ++i)
        if (register_names[i] == register_name) return i;
    return 0;
}

std::string bits_to_hex(std::bitset<8> bits) {
    char buf[8];
    std::snprintf(buf, 8, "0x%02lx", bits.to_ulong());
    return buf;
}

int parse_int(std::string_view view) {return std::stoi(std::string(view));}