#include "file_reader.hpp"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>


std::ofstream fdbg("debug.out");


uint64_t part1(std::string file_path) {
    return 0;
}


uint64_t part2(std::string file_path) {
    return 0;
}


int main(int argc, char *argv[]) {
    std::string file_path = get_file_path(argc, argv);
    fdbg << "Part 1:\n";
    std::cout << "Part 1 : " << part1(file_path) << "\n";
    fdbg << "\n\nPart 2:\n";
    std::cout << "Part 2 : " << part2(file_path) << "\n";
}
