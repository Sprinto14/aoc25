#include "file_reader.hpp"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#define max(a,b) a > b ? a : b
#define abs(x) (x >= 0 ? x : -(x))


std::ofstream fdbg("debug.out");


struct Coord {
    int64_t x;
    int64_t y;

    std::string coord_string() {
        std::stringstream ss;
        ss << "(" << this->x << ", " << this->y << ")";
        return ss.str();
    }
};


std::vector<Coord> parse_input(std::string file_path) {
    auto input = read_file(file_path);

    std::vector<Coord> coords;
    for (auto line : input) {
        unsigned int comma_index = line.find(',');
        std::string x_str = line.substr(0, comma_index);
        std::string y_str = line.substr(comma_index + 1);

        coords.push_back({stoi(x_str), stoi(y_str)});
    }

    return coords;
}


uint64_t part1(std::string file_path) {
    auto coords = parse_input(file_path);

    uint64_t max_area = 0;
    for (unsigned int i = 0; i < coords.size(); i++) {
        for (unsigned int j = i + 1; j < coords.size(); j++) {
            uint64_t area = (abs(coords[j].x - coords[i].x) + 1) * (abs(coords[j].y - coords[i].y) + 1);
            max_area = max(area, max_area);
        }
    }

    return max_area;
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
