#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

int registers[8] = {0};
int memory[256] = {0};

bool equalFlag = false;

vector<string> program;
unordered_map<string, int> labels;

int getRegister(string reg) {
    return stoi(reg.substr(1));
}

int getValue(string value) {
    if (value[0] == 'F') {
        return registers[getRegister(value)];
    }

    return stoi(value);
}

void removeComma(string &text) {
    if (!text.empty() && text.back() == ',') {
        text.pop_back();
    }
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        cout << "Usage: fredasm <program.fred>" << endl;
        return 1;
    }

    ifstream input(argv[1]);

    if (!input.is_open()) {
        cout << "Error: Could not open program." << endl;
        return 1;
    }

    string line;

    // Load instructions and record label locations
    while (getline(input, line)) {
        if (line.empty()) {
            continue;
        }

        if (line.back() == ':') {
            string label = line.substr(0, line.length() - 1);
            labels[label] = program.size();
        }
        else {
            program.push_back(line);
        }
    }

    input.close();

    // Program counter
    int pc = 0;

    while (pc < program.size()) {

        stringstream ss(program[pc]);
        string instruction;

        ss >> instruction;

        if (instruction == "SET") {
            string reg;
            string value;

            ss >> reg >> value;
            removeComma(reg);

            registers[getRegister(reg)] = getValue(value);
        }

        else if (instruction == "COPY") {
            string destination;
            string source;

            ss >> destination >> source;
            removeComma(destination);

            registers[getRegister(destination)] =
                registers[getRegister(source)];
        }

        else if (instruction == "ADD") {
            string reg;
            string value;

            ss >> reg >> value;
            removeComma(reg);

            registers[getRegister(reg)] += getValue(value);
        }

        else if (instruction == "SUB") {
            string reg;
            string value;

            ss >> reg >> value;
            removeComma(reg);

            registers[getRegister(reg)] -= getValue(value);
        }

        else if (instruction == "MUL") {
            string reg;
            string value;

            ss >> reg >> value;
            removeComma(reg);

            registers[getRegister(reg)] *= getValue(value);
        }

        else if (instruction == "DIV") {
            string reg;
            string value;

            ss >> reg >> value;
            removeComma(reg);

            int divisor = getValue(value);

            if (divisor == 0) {
                cout << "Error: Division by zero." << endl;
                return 1;
            }

            registers[getRegister(reg)] /= divisor;
        }

        else if (instruction == "MOD") {
            string reg;
            string value;

            ss >> reg >> value;
            removeComma(reg);

            int divisor = getValue(value);

            if (divisor == 0) {
                cout << "Error: Modulo by zero." << endl;
                return 1;
            }

            registers[getRegister(reg)] %= divisor;
        }

        else if (instruction == "INC") {
            string reg;

            ss >> reg;

            registers[getRegister(reg)]++;
        }

        else if (instruction == "DEC") {
            string reg;

            ss >> reg;

            registers[getRegister(reg)]--;
        }

        else if (instruction == "SWAP") {
            string first;
            string second;

            ss >> first >> second;
            removeComma(first);

            int temp = registers[getRegister(first)];

            registers[getRegister(first)] =
                registers[getRegister(second)];

            registers[getRegister(second)] = temp;
        }

        else if (instruction == "LOAD") {
            string reg;
            int address;

            ss >> reg >> address;
            removeComma(reg);

            if (address < 0 || address > 255) {
                cout << "Error: Invalid memory address." << endl;
                return 1;
            }

            registers[getRegister(reg)] = memory[address];
        }

        else if (instruction == "STORE") {
            string reg;
            int address;

            ss >> reg >> address;
            removeComma(reg);

            if (address < 0 || address > 255) {
                cout << "Error: Invalid memory address." << endl;
                return 1;
            }

            memory[address] = registers[getRegister(reg)];
        }

        else if (instruction == "CMP") {
            string first;
            string second;

            ss >> first >> second;
            removeComma(first);

            equalFlag = getValue(first) == getValue(second);
        }

        else if (instruction == "JMP") {
            string label;

            ss >> label;

            if (labels.find(label) == labels.end()) {
                cout << "Error: Unknown label." << endl;
                return 1;
            }

            pc = labels[label];
            continue;
        }

        else if (instruction == "JE") {
            string label;

            ss >> label;

            if (equalFlag) {
                if (labels.find(label) == labels.end()) {
                    cout << "Error: Unknown label." << endl;
                    return 1;
                }

                pc = labels[label];
                continue;
            }
        }

        else if (instruction == "SHOW") {
            string value;

            ss >> value;

            cout << getValue(value) << endl;
        }

        else if (instruction == "TEXT") {
            string text;

            getline(ss, text);

            if (!text.empty() && text[0] == ' ') {
                text.erase(0, 1);
            }

            if (text.length() >= 2 &&
                text.front() == '"' &&
                text.back() == '"') {

                text = text.substr(1, text.length() - 2);
            }

            cout << text << endl;
        }

        else if (instruction == "END") {
            break;
        }

        else {
            cout << "Error: Unknown instruction "
                 << instruction << endl;

            return 1;
        }

        pc++;
    }

    return 0;
}