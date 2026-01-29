#include "file_reader.hpp"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <sstream>
#include <vector>


std::ofstream fdbg("debug.out");


struct problem_s {
    char op;
    std::vector<uint64_t> values;
};


std::vector<uint64_t> getValues(std::string &line, char delimiter) {
    std::stringstream ss(line);
    std::string numberStr;

    std::vector<uint64_t> output;
    while (std::getline(ss, numberStr, delimiter)) {
        if (numberStr == "") continue;
        output.push_back(std::stoull(numberStr));
    }

    return output;
}


std::vector<char> getOperations(std::string &line, char delimiter) {
    std::vector<char> output;
    for (char c : line) {
        if (c != delimiter) {
            output.push_back(c);
        }
    }

    return output;
}


uint64_t readVerticalNumber(std::vector<std::string> input, size_t col) {
    uint64_t number = 0;
    for (size_t i = 0; i < input.size() - 1; i++) {
        char c = input[i][col];
        if (c == ' ') continue;
        number = (number * 10) + (c - '0');
    }
    return number;
}


std::vector<problem_s> getProblemsVertical(std::vector<std::string> input) {

    size_t inputHeight = input.size();

    std::vector<problem_s> problems;

    // Find each problem by finding the operation for the problem, looking from right to left
    std::vector<uint64_t> values;
    for (int x = input[0].size() - 1; x >= 0; x--) {

        // Keep track of the values we find
        values.push_back(readVerticalNumber(input, x));

        // If we are in the middle of a problem, then skip the export step
        char op = input[inputHeight - 1][x];
        if (op == ' ') continue;

        // Export
        problems.push_back({
            op,
            values
        });

        x--;
        values = {};
    }
    
    return problems;
}


std::vector<problem_s> parseInput(std::string &file_path) {
    auto input = read_file(file_path);

    unsigned int inputHeight = input.size();

    std::vector<problem_s> problems;

    // Get values
    std::vector<std::vector<uint64_t>> values(inputHeight - 1);
    for (size_t i = 0; i < inputHeight - 1; i++) {
        values[i] = getValues(input[i], ' ');
    }

    size_t inputWidth = values[0].size();

    fdbg << inputWidth << " x " << inputHeight - 1 << "\n";

    // Get operations
    std::vector<char> ops = getOperations(input[inputHeight - 1], ' ');

    // Generate problems
    for (unsigned int x = 0; x < inputWidth; x++) {
        std::vector<uint64_t> curValues = {};
        for (unsigned int y = 0; y < inputHeight - 1; y++) {
            // fdbg << values[y][x] << " ";
            curValues.push_back(values[y][x]);
        }
        // fdbg << "\n";
        problems.push_back({ops[x], curValues});
    }

    return problems;
}


uint64_t calculateProblem(problem_s &problem) {
    switch (problem.op) {
        case '+':
            return std::accumulate(problem.values.begin(), problem.values.end(), 0ull, [](uint64_t a, uint64_t b){return a + b;});
        case '*':
            return std::accumulate(problem.values.begin(), problem.values.end(), 1ull, [](uint64_t a, uint64_t b){return a * b;});
        default:
            return 0;
    }
}


uint64_t sumProblems(std::vector<problem_s> problems) {
    uint64_t output = 0;
    for (auto problem : problems) {
        for (auto val : problem.values) {
            fdbg << val << " " << problem.op << " ";
        }
        fdbg << "= " << calculateProblem(problem) << "\n";
        output += calculateProblem(problem);
    }
    return output;
}


uint64_t part1(std::string file_path) {
    auto problems = parseInput(file_path);
    return sumProblems(problems);
}


uint64_t part2(std::string file_path) {
    auto input = read_file(file_path);
    auto problems = getProblemsVertical(input);
    return sumProblems(problems);
}


int main(int argc, char *argv[]) {
    std::string file_path = get_file_path(argc, argv);
    fdbg << "Part 1:\n";
    std::cout << "Part 1 : " << part1(file_path) << "\n";
    fdbg << "\n\nPart 2:\n";
    std::cout << "Part 2 : " << part2(file_path) << "\n";
}
