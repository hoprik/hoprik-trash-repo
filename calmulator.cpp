#include <iostream>
#include <string>
#include <bitset>
#include <string_view>
#include <vector>

int registers[4] = {0};
const bool ASM_ENCODER = true;
const bool ASM_MOCK = true;

void log(std::string text){
  if (ASM_ENCODER) {
    std::cout << text << "\n";
  }
}

char getRegisterName(int registerCode){
    switch (registerCode) {
        case 0: return 'A';
        case 1: return 'B';
        case 2: return 'C';
        case 3: return 'D';
    }
    return 'N';
}

void execute_instruction(std::string hex){
    unsigned long long num = std::stoull(hex, nullptr, 16);

    std::bitset<8> bits(num);

    if (bits[7] == 0) {
        registers[3] = num & 0b01111111;
        log(std::string("MOV I ") + std::to_string(registers[3]));
    }

   int dst = (num & 0b00001100) >> 2;
   int src =  num & 0b00000011;
    if (bits[7] == 1){
        if (bits[6] == 1){
            if (bits[2] == 0) {
                log(std::string("IN  ")+ getRegisterName(src));
                if (ASM_MOCK) {
                    registers[src] = 0;
                }else{
                  std::cin >> registers[src];
                }
            }else{
              if (!ASM_MOCK) {
                std::cout << registers[src] << "\n";
              }
                log(std::string("OUT ")+ getRegisterName(src));
            }
        }
        else{
           if (bits[5] == 0) {
             if (bits[4] == 0) {
               registers[dst] += registers[src];
               log(std::string("ADD ")+ getRegisterName(src) +" "+getRegisterName(dst));
             } else {
               registers[dst] -= registers[src];
               log(std::string("SUB ")+ getRegisterName(src) +" "+getRegisterName(dst));
             }
           } else {
             if (bits[4] == 0) {
               registers[dst] *= registers[src];
               log(std::string("MUL ")+ getRegisterName(src) +" "+getRegisterName(dst));
             } else {
               if (registers[src] == 0) {
               } else {
                 registers[dst] /= registers[src];
               log(std::string("DIV ")+ getRegisterName(src) +" "+getRegisterName(dst));
               }
             }
           }
        }
    }
}

std::vector<std::string_view> split_sv(std::string_view s, std::string_view delim) {
    std::vector<std::string_view> result;
    size_t pos = 0;
    while (true) {
        size_t found = s.find(delim, pos);
        if (found == std::string_view::npos) {
            result.push_back(s.substr(pos));
            break;
        }
        result.push_back(s.substr(pos, found - pos));
        pos = found + delim.size();
    }
    return result;
}

int main() {
    std::string program = "C0 04 83 C1 A1 07 93 C4";
    std::vector<std::string_view> split = split_sv(program, " ");
    for (int i = 0; i < split.size(); ++i) {
        execute_instruction(std::string(split[i]));
    }
    
    return 0;
}
