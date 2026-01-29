#include "file_reader.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <unordered_set>
#include <sstream>
#include <string>
#include <vector>

#define max(a, b) a > b ? a : b

std::ofstream fdbg("debug.out");


struct coord_s {
    int64_t x, y, z;
};


std::vector<coord_s> parseInput(std::string filePath) {
    auto input = read_file(filePath);

    std::vector<coord_s> coords;
    for (std::string line : input) {
        std::stringstream ss(line);
        std::string xStr, yStr, zStr;
        std::getline(ss, xStr, ',');
        std::getline(ss, yStr, ',');
        std::getline(ss, zStr);

        coords.push_back({
            std::stoll(xStr),
            std::stoll(yStr),
            std::stoll(zStr)
        });
    }

    return coords;
}


uint64_t calculateDistanceSqr(coord_s j0, coord_s j1) {
    int64_t xDiff = j0.x - j1.x;
    int64_t yDiff = j0.y - j1.y;
    int64_t zDiff = j0.z - j1.z;
    return xDiff*xDiff + yDiff*yDiff + zDiff*zDiff;
}


std::vector<std::tuple<uint64_t, size_t, size_t>> findAllDistances(std::vector<coord_s> coords) {
    size_t numJunctions = coords.size();

    std::vector<std::tuple<uint64_t, size_t, size_t>> distances; // {{distance, junction0, junction1}, ...}
    for (size_t i = 0; i < numJunctions; i++) {
        for (size_t j = i + 1; j < numJunctions; j++) {
            distances.push_back({
                calculateDistanceSqr(coords[i], coords[j]),
                i,
                j
            });
        }
    }

    return distances;
}


void printConnections(std::vector<std::shared_ptr<std::unordered_set<size_t>>> connections) {
    fdbg << "Connections:\n";
    for (size_t i = 0; i < connections.size(); i++) {
        fdbg << i << " : " << std::hex << connections[i] << " : " << std::dec;
        for (size_t i : *connections[i]) {
            fdbg << i << ", ";
        }
        fdbg << "\n";
    }
    fdbg << "\n\n";
}

/// @brief Make a connection between the given junction boxes. If they are already in the same circuit, returns false. If they are not, then they are connected and we return true. 
/// @param connections 
/// @param j0 
/// @param j1 
/// @return False if the junction boxes are already connected, true otherwise. 
bool makeConnection(std::vector<std::shared_ptr<std::unordered_set<size_t>>> &connections, size_t j0, size_t j1) {

    // If they are already in the same circuit, then do nothing
    if (connections[j0]->contains(j1)) 
        return false;

    // Find the smaller of the two sets
    auto [jSmall, jBig] = connections[j0]->size() > connections[j1]->size() ? std::tuple<size_t, size_t>({j1, j0}) : std::tuple<size_t, size_t>({j0, j1});
    connections[jBig]->insert(connections[jSmall]->begin(), connections[jSmall]->end());

    // Replace all pointers to the smaller set with pointers to the bigger set
    auto jSmallPtr = connections[jSmall];
    for (auto &ptr : connections) {
        if (ptr == jSmallPtr) {
            ptr = connections[jBig];
        }
    }

    return true;
}


uint64_t part1(std::string filePath, size_t numConnections) {

    auto coords = parseInput(filePath);
    size_t numJunctions = coords.size();
    auto distances = findAllDistances(coords);

    // Sort the distances smallest to largest
    std::sort(distances.begin(), distances.end());

    // Initialise the connections map
    // This is set up with a collection of sets (one per junction box)
    // These sets are pointed at by unique pointers, which are in turn pointed at by shared pointers
    std::vector<std::shared_ptr<std::unordered_set<size_t>>> connections; // Map from junction index to the set they are in
    for (size_t i = 0; i < numJunctions; i++) {
        std::shared_ptr<std::unordered_set<size_t>> newSetPtr(new std::unordered_set<size_t>({i}));
        connections.push_back(newSetPtr);
    }

    // Make the numConnections shortest connections
    for (auto [dist, j0, j1] : distances) {
        if (numConnections-- == 0) break;
        makeConnection(connections, j0, j1);
    }

    // Go through and get the sizes of the resulting circuits
    std::map<size_t, std::unordered_set<std::shared_ptr<std::unordered_set<size_t>>>> circuitCounts;
    for (auto ptr : connections) {
        size_t setSize = ptr->size();
        circuitCounts[setSize].insert(ptr);
    }

    int remainingCircuits = 3;
    uint64_t output = 1;
    for (auto it = circuitCounts.rbegin(); it != circuitCounts.rend(); it++) {
        auto [circuitSize, circuitSet] = *it;

        if (remainingCircuits <= 0) break;

        size_t numCircuits = circuitSet.size();

        int diff = max(int(numCircuits - remainingCircuits), 0);

        for (size_t i = diff; i < numCircuits; i++) {
            fdbg << "Multiplying by " << circuitSize << "\n";
            output *= circuitSize;
        }
        // fdbg << "\n";

        remainingCircuits -= numCircuits;
    }

    return output;
}


uint64_t part2(std::string filePath) {

    // Junctions will be connected in order of distance (smallest to largest)
    // When a junction connects to something already in its circuit, nothing happens, so we can ignore this step
    // Hence the last junctions to be connected is the last connection to form a minimum spanning tree
    // If we first form the minimum spanning tree, and track the last elements to be connected, then we have done the task.

    auto coords = parseInput(filePath);
    size_t numJunctions = coords.size();
    auto distances = findAllDistances(coords);

    std::sort(distances.begin(), distances.end());

    // Connect boxes that aren't in the same circuit
    std::vector<std::shared_ptr<std::unordered_set<size_t>>> connections; // Map from junction index to the set they are in
    for (size_t i = 0; i < numJunctions; i++) {
        std::shared_ptr<std::unordered_set<size_t>> newSetPtr(new std::unordered_set<size_t>({i}));
        connections.push_back(newSetPtr);
    }

    // Make connections until there is only one graph remaining
    uint32_t numGraphs = coords.size();
    for (auto [dist, j0, j1] : distances) {
        numGraphs -= makeConnection(connections, j0, j1);
        if (numGraphs == 1) {
            return coords[j0].x * coords[j1].x;
        }
    }

    return 0;
}


int main(int argc, char *argv[]) {
    std::string file_path = get_file_path(argc, argv);
    fdbg << "Part 1:\n";
    std::cout << "Part 1 : " << part1(file_path, 1000) << "\n";
    fdbg << "\n\nPart 2:\n";
    std::cout << "Part 2 : " << part2(file_path) << "\n";
}
