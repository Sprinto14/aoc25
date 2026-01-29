#include "file_reader.hpp"

#include <cstdint>
#include <iostream>
#include <fstream>
#include <numeric>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <tuple>
#include <cmath>


std::ofstream fdbg("debug.out");


uint64_t intPow(int x, int exp) {
    uint64_t output = 1;
    for (int i = 0; i < exp; i++) {
        output *= x;
    }
    return output;
}


std::vector<std::tuple<std::string, std::string>> parse_input(std::string file_path) {

    std::ifstream f(file_path);
    if (!f.is_open()) {
        std::cout << "Failed to open file" << file_path << "\n";
        return {};
    }

    std::string line;
    std::vector<std::tuple<std::string, std::string>> output;
    while (std::getline(f, line, ',')) {
        std::string item0, item1;
        std::stringstream ss(line);
        std::getline(ss, item0, '-');
        std::getline(ss, item1);
        
        // std::cout << item0 << " - " << item1 << "\n";

        output.push_back({item0,  item1});
    }

    return output;
}


uint64_t generateDuplicationFactor(uint64_t numberPoT, uint64_t numDuplicates) {
    unsigned long long output = 1, pot = numberPoT;
    for (unsigned int i = 1; i < numDuplicates; i++) {
        output += pot;
        pot *= numberPoT;
    }
    return output;
}


std::set<uint64_t> findDuplicatedNumbers(std::string lowerBoundStr, std::string upperBoundStr, unsigned int numDuplicates) {

    std::set<uint64_t> output;
    uint64_t outputSum = 0;

    uint64_t minVal = std::stoll(lowerBoundStr);
    uint64_t maxVal = std::stoll(upperBoundStr);

    int lowerBoundSize = lowerBoundStr.size();
    int minLength = lowerBoundStr.size() / numDuplicates;

    fdbg << minVal << " - " << maxVal << "\n";

    uint64_t number, numberSize, numberPoT;
    if (lowerBoundSize % numDuplicates != 0) {
        numberSize = minLength + 1;
        number = intPow(10, minLength);
    } else {
        number = std::stoll(lowerBoundStr.substr(0, minLength));
        numberSize = minLength;
    }

    numberPoT = intPow(10, numberSize);
    uint64_t dupFactor = generateDuplicationFactor(numberPoT, numDuplicates);

    fdbg << number << " , " << numberSize << " , " << numberPoT << " , " << numDuplicates << "\n";
    uint64_t dupNumber = number * dupFactor;
    while (dupNumber <= maxVal) {
        fdbg << number << " : " << dupNumber << "\n";

        if (dupNumber >= minVal) {
            output.insert(dupNumber);
            outputSum += dupNumber;
        }

        number++;
        if (number == numberPoT) {
            numberPoT *= 10;
            numberSize++;
            dupFactor = generateDuplicationFactor(numberPoT, numDuplicates);
        }

        dupNumber = number * dupFactor;
    }

    fdbg << "\nSet: ";
    for (auto number : output) {
        fdbg << number << ", ";
    }

    fdbg << "\n\n";

    return output;
}


uint64_t part1(std::string file_path) {
    std::vector<std::tuple<std::string, std::string>> ranges = parse_input(file_path);

    // We only need to consider numbers that are of the lowerBound <= length <= upperBound
    // All duplicated numbers will have even length
    // Hence, if we take the rounded down half-length length of the number (lowerBoundStr.size() / 2), 
    // We can then iterate through and generate possible duplicate numbers until we exceed (upperBound.size() / 2)

    uint64_t output = 0, debug = 0;
    for (auto [lowerBoundStr, upperBoundStr] : ranges) {
        auto numbers = findDuplicatedNumbers(lowerBoundStr, upperBoundStr, 2);
        output += std::accumulate(numbers.begin(), numbers.end(), 0ull);
    }

    fdbg << "output = " << output << " ; debug = " << debug << "\n\n";

    return output;
}


uint64_t part2(std::string file_path) {
    std::vector<std::tuple<std::string, std::string>> ranges = parse_input(file_path);

    uint64_t output = 0;
    for (auto [lowerBoundStr, upperBoundStr] : ranges) {
        int upperBoundSize = upperBoundStr.size();
        std::set<uint64_t> numbers = {};
        for (int i = 2; i <= upperBoundSize; i++) {
            auto newNumbers = findDuplicatedNumbers(lowerBoundStr, upperBoundStr, i);
            numbers.insert(newNumbers.begin(), newNumbers.end());
        }
        output += std::accumulate(numbers.begin(), numbers.end(), 0ull);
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
