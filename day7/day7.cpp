#include "file_reader.hpp"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <unordered_set>
#include <vector>


std::ofstream fdbg("debug.out");


size_t findNextSplitterInColumn(
    std::vector<std::vector<size_t>> &splitters,
    size_t col, 
    size_t y
) {
    // // Catch no more splitters in column
    // if (*splitters[col].rend() >= splitters[col].size()) return -1;
    
    // Find the first value higher than the current y
    auto nextY = std::upper_bound(splitters[col].begin(), splitters[col].end(), y);
    if (nextY == splitters[col].end()) return -1;

    // Return the next splitter y
    return *nextY;
}


void printNextY(std::map<size_t, std::unordered_set<size_t>> nextY) {
    for (auto [y, cols] : nextY) {
        fdbg << y << " : ";
        for (auto col : cols) {
            fdbg << col << " , ";
        }
        fdbg << "\n\n";
    }
}


std::tuple<size_t, std::vector<std::vector<size_t>>> parseInput(std::string file_path) {
    auto input = read_file(file_path);

    size_t inputHeight = input.size();
    size_t inputWidth = input[0].size();

    // Find the start column
    size_t startColumn = input[0].find('S') + 1;

    // Find the coordinates of any splits, organised by column
    std::vector<std::vector<size_t>> splitters = {{}};
    for (size_t x = 0; x < inputWidth; x++) {
        splitters.push_back({});
        for (size_t y = 0; y < inputHeight; y++) {
            if (input[y][x] == '^') {
                splitters[x + 1].push_back(y);
            }
        }
    }
    splitters.push_back({});

    return {startColumn, splitters};
}


void splitIntoColumn(std::vector<std::vector<size_t>> &splitters, std::map<size_t, std::unordered_set<size_t>> &nextY, size_t col, size_t y) {
    size_t nextSplitter = findNextSplitterInColumn(splitters, col, y);
    if (nextSplitter != (size_t)-1) {
        nextY[nextSplitter].insert(col);
    }
}


uint64_t part1(std::string file_path) {

    auto [startColumn, splitters] = parseInput(file_path);

    // We will keep track of all of the existing columns we are following, and where the next splitter in the column is
    // Then we search through the current columns and increase y up to the smallest next value
    // At that new y, evaluate any splittings at that level, and remove those from the hashmap
    // Then repeat.
    std::map<size_t, std::unordered_set<size_t>> nextY;

    nextY[findNextSplitterInColumn(splitters, startColumn, 0)].insert(startColumn);
    uint64_t numSplits = 0;
    while (!nextY.empty()) {

        // Find the splitter(s) that have the smallest y
        auto [curY, cols] = *nextY.begin();
        std::vector<size_t> colsCopy(cols.begin(), cols.end());
        for (auto col : colsCopy) {
            splitIntoColumn(splitters, nextY, col - 1, curY);
            splitIntoColumn(splitters, nextY, col + 1, curY);
            numSplits++;
        }

        nextY.erase(curY);
    }

    return numSplits;
}


uint64_t part2(std::string file_path) {
    
    auto [startColumn, splitters] = parseInput(file_path);

    // We will keep track of all of the existing columns we are following, and where the next splitter in the column is
    // Then we search through the current columns and increase y up to the smallest next value
    // At that new y, evaluate any splittings at that level, and remove those from the hashmap
    // Then repeat.
    std::map<size_t, std::unordered_set<size_t>> nextY;
    std::vector<size_t> columnWeight(splitters.size(), 0); // Maps column to number of paths currently on that column

    nextY[findNextSplitterInColumn(splitters, startColumn, 0)].insert(startColumn);
    columnWeight[startColumn] = 1;
    while (!nextY.empty()) {

        // Find the splitter(s) that have the smallest y
        auto [curY, cols] = *nextY.begin();
        for (auto col : cols) {
            splitIntoColumn(splitters, nextY, col - 1, curY);
            splitIntoColumn(splitters, nextY, col + 1, curY);
            columnWeight[col - 1] += columnWeight[col];
            columnWeight[col + 1] += columnWeight[col];
            columnWeight[col] = 0;
        }

        nextY.erase(curY);
    }



    return std::accumulate(columnWeight.begin(), columnWeight.end(), 0ull);
}


int main(int argc, char *argv[]) {
    std::string file_path = get_file_path(argc, argv);
    fdbg << "Part 1:\n";
    std::cout << "Part 1 : " << part1(file_path) << "\n";
    fdbg << "\n\nPart 2:\n";
    std::cout << "Part 2 : " << part2(file_path) << "\n";
}
