#include "file_reader.hpp"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>


#define max(a,b) a > b ? a : b


std::ofstream fdbg("debug.out");

std::tuple<std::vector<std::tuple<uint64_t, uint64_t>>, std::vector<uint64_t>> parseInputBasic(std::string file_path) {
    auto input = read_file(file_path);
    size_t inputSize = input.size();

    // Find the blank line
    std::vector<std::tuple<uint64_t, uint64_t>> ranges;
    size_t i = 0;
    for (; input[i] != ""; i++) {
        int delimIndex = input[i].find('-');
        uint64_t minVal = std::stoull(input[i].substr(0, delimIndex));
        uint64_t maxVal = std::stoull(input[i].substr(delimIndex + 1));
        ranges.push_back({minVal, maxVal});
    }

    std::vector<uint64_t> values;
    for (i = i + 1; i < inputSize; i++) {
        values.push_back(std::stoull(input[i]));
    }

    return {ranges, values};
}


std::vector<std::tuple<uint64_t, uint64_t>> combineRanges(std::vector<std::tuple<uint64_t, uint64_t>> &ranges) {
    // Sort the ranges by first value
    std::sort(ranges.begin(), ranges.end());

    // Go through and combine ranges in order into a new array
    std::vector<std::tuple<uint64_t, uint64_t>> output;
    auto [curMin, curMax] = ranges[0];
    for (auto [minVal, maxVal] : ranges) {
        // End state - min > curMax
        if (minVal > curMax) {
            output.push_back({curMin, curMax});
            curMin = minVal;
            curMax = maxVal;
            continue;
        }

        // Otherwise, combine
        curMax = max(curMax, maxVal);
    }

    output.push_back({curMin, curMax});

    return output;
}


std::tuple<std::vector<std::tuple<uint64_t, uint64_t>>, std::vector<uint64_t>> parseInput(std::string file_path) {
    auto [ranges, values] = parseInputBasic(file_path);
    ranges = combineRanges(ranges);

    return {ranges, values};
}


uint64_t part1(std::string file_path) {
    auto [ranges, values] = parseInput(file_path);

    for (auto [minVal, maxVal] : ranges) {
        fdbg << minVal << " - " << maxVal << "\n";
    }

    // Go through each input in turn and binary search minimum values to find the first range in which it would fit
    uint64_t output = 0;
    for (auto value : values) {
        auto range = std::upper_bound(
            ranges.begin(), 
            ranges.end(), 
            value, 
            [](uint64_t val, std::tuple<uint64_t, uint64_t> range) -> bool {
                return val <= std::get<1>(range);
            }
        );

        if (range == ranges.end()) {
            fdbg << value << " outside of ranges\n";
            continue;
        }
        auto [minVal, maxVal] = *range;
        fdbg << value << " in range " << minVal << " - " << maxVal << "? ";
        if (minVal <= value && value <= maxVal) {
            output++;
            fdbg << "True!";
        }
        fdbg << "\n";
    }

    return output;
}


uint64_t part2(std::string file_path) {
    auto [ranges, values] = parseInput(file_path);

    uint64_t output = 0;
    for (auto [minVal, maxVal] : ranges) {
        output += maxVal - minVal + 1;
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