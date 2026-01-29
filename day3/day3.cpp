#include "file_reader.hpp"

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>


#define max(a, b) a > b ? a : b

std::ofstream fdbg("debug.out");


const int NUM_BATTERIES = 12;


uint64_t part1(std::string file_path) {
    auto input = read_file(file_path);

    uint64_t output = 0;
    for (auto line : input) {
        int max = 0, secondMax = 0;

        size_t lineSize = line.size();
        for (size_t i = 0; i < lineSize - 1; i++) {
            int val = line[i] - '0';
            if (val > max) {
                max = val;
                secondMax = 0;
            } else if (val > secondMax) {
                secondMax = val;
            }
        }

        int finalVal = line[lineSize - 1] - '0';
        secondMax = max(secondMax, finalVal);

        fdbg << line << " : " << max << secondMax << "\n";
        output += 10 * max + secondMax;
    }

    return output;
}


void setNewValue(std::array<int, NUM_BATTERIES> &arr, int index, int value) {
    arr[index] = value;
    for (int i = index + 1; i < NUM_BATTERIES; i++) {
        arr[i] = 0;
    }
}


uint64_t part2(std::string file_path) {
    auto input = read_file(file_path);

    uint64_t output = 0;
    for (auto line : input) {

        std::array<int, NUM_BATTERIES> maxArr = {};

        int lineSize = line.size();
        for (int i = 0; i < lineSize; i++) {
            int startIndex = max(i - lineSize + NUM_BATTERIES, 0); // Once there are too few values left, we can no longer update the earlier max values
            int val = line[i] - '0';
            for (int j = startIndex; j < NUM_BATTERIES; j++) {
                if (val > maxArr[j]) {
                    setNewValue(maxArr, j, val);
                    break;
                }
            }
        }

        fdbg << line << " : ";
        for (int i : maxArr) {
            fdbg << i;
        }
        fdbg << "\n";

        uint64_t pot = 1;
        for (int i = NUM_BATTERIES - 1; i >= 0; i--) {
            output += maxArr[i] * pot;
            pot *= 10;
        }
    }

    return output;
}


int main(int argc, char *argv[]) {
    std::string file_path = get_file_path(argc, argv);
    fdbg << "Part 1:\n";
    std::cout << "Part 1 : " << part1(file_path) << "\n";
    fdbg << "\n\nPart 2:\n";
    std::cout << "Part 2 : " << part2(file_path) << "\n";
}
