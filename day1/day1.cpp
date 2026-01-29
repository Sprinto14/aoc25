#include "file_reader.hpp"

#include <iostream>
#include <string>
#include <vector>

const int DIAL_START = 50;
const int DIAL_MAX = 100;


int part1(std::string &file_path) {
    unsigned int num_zeros_seen = 0;

    std::vector<std::string> lines = read_file(file_path);

    int dial = DIAL_START;
    for (unsigned int i = 0; i < lines.size(); i++) {
        std::string line = lines[i];
        int sign = ((line[0] == 'L') ? -1 : 1);
        int number = std::stoi(line.substr(1));
        dial = (dial + sign * number + DIAL_MAX) % DIAL_MAX;
        num_zeros_seen += (dial == 0);
    }

    return num_zeros_seen;
}


int part2(std::string &file_path) {
    unsigned int num_zeros_seen = 0;

    std::vector<std::string> lines = read_file(file_path);

    int dial = DIAL_START;
    for (unsigned int i = 0; i < lines.size(); i++) {
        std::string line = lines[i];
        int sign = ((line[0] == 'L') ? -1 : 1);
        int number = std::stoi(line.substr(1));

        // Edge case - we don't gain a zero if we don't turn the dial at all
        if (number == 0) {
            continue;
        }

        // Handle +ve and -ve cases separately
        if (sign == 1) {
            num_zeros_seen += (dial + number) / DIAL_MAX;
        } else {
            if (dial != 0) {
                dial -= DIAL_MAX;
            }
            
            // 0 <= dial < DIAL_MAX
            // if number < dial, then dial - number < DIAL_MAX, so this is 0
            // if number >= dial, then we should get at least 1
            num_zeros_seen += -(dial - number) / DIAL_MAX;
        }

        dial = (dial + sign * number) % DIAL_MAX;
        dial = (dial < 0) ? dial + DIAL_MAX : dial;
        std::cout << dial << " : " << num_zeros_seen << "\n";
    }

    return num_zeros_seen;
}


int part2_naive(std::string &file_path) {

    unsigned int num_zeros_seen = 0;

    std::vector<std::string> lines = read_file(file_path);

    int dial = DIAL_START;
    for (unsigned int i = 0; i < lines.size(); i++) {
        std::string line = lines[i];
        int sign = ((line[0] == 'L') ? -1 : 1);
        int number = std::stoi(line.substr(1));

        for (int i = number; i > 0; i--) {
            dial += sign;

            if (dial < 0) {
                dial += DIAL_MAX;
            } else if (dial >= DIAL_MAX) {
                dial -= DIAL_MAX;
            }

            if (dial == 0) {
                num_zeros_seen++;
            }
        }
    }

    return num_zeros_seen;
}


int main(int argc, char *argv[]) {
    std::string file_path = get_file_path(argc, argv);
    std::cout << "Part 1 : " << part1(file_path) << "\n";
    std::cout << "Part 2 : " << part2_naive(file_path) << "\n";
}
