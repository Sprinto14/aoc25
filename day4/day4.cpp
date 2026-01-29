#include "file_reader.hpp"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>


std::ofstream fdbg("debug.out");


struct map_s {
    std::vector<std::string> grid;
    size_t width;
    size_t height;
};


map_s parseInput(std::string file_path) {
    auto input = read_file(file_path);

    size_t mapWidth = input[0].size() + 2;
    size_t mapHeight = input.size() + 2;
    std::vector<std::string> map(mapHeight, std::string(mapWidth, '.'));
    std::string emptyRow(mapWidth, '.');
    map[0] = emptyRow;
    for (size_t i = 0; i < input.size(); i++) {
        map[i + 1] = "." + input[i] + ".";
    }
    map[mapHeight - 1] = emptyRow;

    return {map, mapWidth, mapHeight};
}


void printMap(map_s &map) {
    for (auto s : map.grid) {
        fdbg << s << "\n";
    }
}


int countNearbyRolls(map_s &map, int x, int y) {
    return (map.grid[y - 1][x - 1] == '@')
         + (map.grid[y - 1][x] == '@')
         + (map.grid[y - 1][x + 1] == '@')
         + (map.grid[y][x - 1] == '@')
         + (map.grid[y][x + 1] == '@')
         + (map.grid[y + 1][x - 1] == '@')
         + (map.grid[y + 1][x] == '@')
         + (map.grid[y + 1][x + 1] == '@');
}


uint64_t removeRolls(map_s &map, bool liveRemove = false) {

    uint64_t accessibleRolls = 0;
    for (size_t y = 1; y < map.height - 1; y++) {
        for (size_t x = 1; x < map.width - 1; x++) {
            if (map.grid[y][x] == '@' && countNearbyRolls(map, x, y) < 4) {
                accessibleRolls++;
                if (liveRemove) {
                    map.grid[y][x] = '.';
                }
            }
        }
    }

    return accessibleRolls;
}


uint64_t part1(std::string file_path) {
    map_s map = parseInput(file_path);
    return removeRolls(map, false);

}


uint64_t part2(std::string file_path) {
    map_s map = parseInput(file_path);

    map_s debug(map);
    for (size_t i = 0; i < map.height; i++) {
        debug.grid[i] = map.grid[i].c_str();
    }

    uint64_t output = 0, accessibleRolls = 0;
    do {
        accessibleRolls = removeRolls(map, true);
        fdbg << accessibleRolls << "\n";
        output += accessibleRolls;
    }
    while (accessibleRolls > 0);

    return output;
}


int main(int argc, char *argv[]) {
    std::string file_path = get_file_path(argc, argv);
    fdbg << "Part 1:\n";
    std::cout << "Part 1 : " << part1(file_path) << "\n";
    fdbg << "\n\nPart 2:\n";
    std::cout << "Part 2 : " << part2(file_path) << "\n";
}
