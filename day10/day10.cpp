#include "file_reader.hpp"

#include <bitset>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <queue>
#include <stack>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>


#define BINARY(x) std::bitset<sizeof(x)>(x)

std::ofstream fdbg("debug.out");


template<typename T>
void print_vector(std::vector<T> vec, bool binary = false) {
    fdbg << "[";
    for (auto item : vec) {
        if (binary) {
            fdbg << BINARY(item) << ", ";
        } else {
            fdbg << item << ", ";
        }
    }
    fdbg << "]\n";
}


template<typename T>
void print_binary(T x) {
    std::bitset<sizeof(T)> x_b(x);
    fdbg << x_b(x);
}


unsigned int parse_lights(std::string &input, size_t &index) {
    unsigned int lights = 0;
    for (index = 1; input[index] != ']'; index++) {
        lights |= (input[index] == '#' ? 1 : 0) << (index - 1);
    }
    return lights;
}


std::tuple<std::vector<unsigned int>, std::vector<unsigned int>> parse_buttons(std::string &input, size_t &index) {

    // Assuming that each button value is < 10
    std::vector<unsigned int> buttons, button_lengths;
    while (input[index] == '(') {
        unsigned int value = 0;
        unsigned int button_length = 0;
        for (index++; input[index - 1] != ')'; index += 2) {
            fdbg << input[index] << " ; ";
            value |= 1 << (input[index] - '0');
            button_length++;
        }
        fdbg << " ;;; ";
        buttons.push_back(value);
        button_lengths.push_back(button_length);
        index++;
    }
    return {buttons, button_lengths};
}


std::vector<unsigned int> parse_joltages(std::string &input, size_t &index) {

    if (input[index] != '{') {
        return {};
    }

    std::vector<unsigned int> joltages;

    index++;
    while (true) {
        size_t next_index = input.substr(index).find(',');

        if (next_index == input.npos) {
            next_index = input.substr(index).find('}') + index;
            const std::string token = input.substr(index, next_index - index);
            joltages.push_back(std::stoul(token));
            return joltages;
        }

        next_index += index;

        const std::string token = input.substr(index, next_index - index);
        try {
            fdbg << token << " :: ";
            uint32_t token_int = std::stoul(token);
            joltages.push_back(token_int);
        } 
        catch (std::invalid_argument const&) {
            fdbg << "Failed to parse token " << token << std::endl;
        }
        index = next_index + 1;
    }
}


std::tuple<unsigned int, std::vector<unsigned int>, std::vector<unsigned int>, std::vector<unsigned int>> parse_line(std::string &line) {
    size_t index;
    unsigned int lights = parse_lights(line, index);
    index += 2;
    auto [buttons, button_lengths] = parse_buttons(line, index);
    std::vector<unsigned int> joltages = parse_joltages(line, index);

    return {lights, buttons, button_lengths, joltages};
}


unsigned int solve_lights(unsigned int lights, std::vector<unsigned int> &buttons) {
    // One approach would be to use a set to track the visited states, and have a queue to track which states I am considering
    // I would start with the output, and then apply each of the buttons, pushing the new state to the queue
    // This would lead to lots of states being generated multiple times before being caught by the set.
    // To get around this, we can have an index to go with each one, which is incremented to just after the button we have just tried
    // One way of viewing the problem is that we are starting with the first button and making a choice - either press the button or don't
    // As we work our way through we will then only press each button once and only visit every possible state once, which I think must therefore be optimal
    // If we get a 0 state at any point, then we are done, and we can return the number of presses taken to get to that state. 
    // The downside here is that the number of button presses as we go does not stay consistent. 

    struct State {
        unsigned int lights;
        unsigned int index;
    };

    if (lights == 0) return 0;

    std::unordered_set<unsigned int> visited;
    std::queue<State> q;
    q.push({
        lights,
        0,
    });

    unsigned int num_buttons_pressed = 0;
    while (!q.empty()) {

        size_t q_size = q.size();

        for (size_t _ = 0; _ < q_size; _++) {
            State cur_state = q.front();
            q.pop();
            visited.insert(cur_state.lights);

            for (unsigned int i = cur_state.index; i < buttons.size(); i++) {

                unsigned int new_state = cur_state.lights ^ buttons[i];

                if (new_state == 0) return num_buttons_pressed + 1;
                if (visited.contains(new_state)) continue;

                q.push({
                    new_state,
                    i + 1,
                });
            }
        }

        num_buttons_pressed++;
    }

    return 0;
}


uint64_t part1(std::string file_path) {
    auto input = read_file(file_path);

    uint64_t output = 0;
    for (auto line : input) {
        auto [lights, buttons, button_lengths, joltages] = parse_line(line);
        fdbg << "Lights: " << BINARY(lights) << "\n";
        fdbg << "Buttons: ";
        print_vector(buttons, true);
        fdbg << "Joltages: ";
        print_vector(joltages, false);

        uint16_t min_presses = solve_lights(lights, buttons);
        fdbg << "Min presses: " << min_presses << "\n\n\n";
        output += min_presses;

    }
    return output;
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
