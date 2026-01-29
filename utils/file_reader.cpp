#include "file_reader.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>


std::string get_file_path(int argc, char *argv[]) {
    if (argc != 2) {
        std::cout << "Invalid file path given\n";
        exit(-1);
    }

    std::string file_path = argv[1];
    std::ifstream f(file_path);
    if (!f.is_open()) {
        std::cout << "Unable to open file " << argv[1] << "\n";
        exit(-2);
    }

    return argv[1];
}


std::vector<std::string> read_file(std::string file_path) {
    std::ifstream f(file_path);
    if (!f.is_open()) {
        std::cout << "Failed to open file" << file_path << "\n";
        return {};
    }

    std::string line;
    std::vector<std::string> output;
    while (std::getline(f, line)) {
        output.push_back(line);
    }

    f.close();
    
    return output;
}
