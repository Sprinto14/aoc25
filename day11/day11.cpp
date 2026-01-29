#include "file_reader.hpp"

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <memory>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>


std::ofstream fdbg("debug.out");

#define NAME_LENGTH 3
#define ENTRANCE_NAME "you"
#define EXIT_NAME "out"


struct Node {
    unsigned int name;
    std::vector<unsigned int> inputs;
    std::vector<unsigned int> outputs;
    unsigned int ordering;
    unsigned int paths_to_exit = 0;
    unsigned int num_outputs = 0;
};


unsigned int hash_string(std::string str) {
    unsigned int output = 0;
    for (char c : str) {
        output *= 26;
        output += c - 'a';
    }
    return output;
}


void topological_sort(std::unordered_map<unsigned int, Node> &graph) {

    // Traverse the graph in reverse order to create a dp solution
    // Assume there are no loops
    Node* exit_node = &graph[hash_string(EXIT_NAME)];
    exit_node->paths_to_exit = 1;

    std::queue<Node*> q;
    std::unordered_set<unsigned int> queued;
    q.push(exit_node);

    unsigned int top_order = 0;
    while (!q.empty()) {

        // Iterate through the nodes until we find one that doesn't need re-sorting
        Node *node = q.front();
        q.pop();
        node->ordering = top_order++;

        for (unsigned int input_hash : node->inputs) {
            Node* next = &graph[input_hash];
            next->paths_to_exit += node->paths_to_exit;
            next->num_outputs--;

            if (next->num_outputs == 0) q.push(next);
        }
    }
}


std::unordered_map<unsigned int, Node> generate_graph(std::string file_path) {
    std::ifstream f(file_path);
    if (!f.is_open()) {
        std::cout << "Failed to open file" << file_path << "\n";
        return {};
    }

    std::string line;
    std::unordered_map<unsigned int, std::vector<unsigned int>> name_map;
    std::unordered_map<unsigned int, Node> node_map;
    while (std::getline(f, line)) {
        // Calculate the number of outputs based on the fixed name length
        // line.size() = (NAME_LENGTH + 1) * (num_outputs + 1)
        // Each output string lies at pos=5 + n * (NAME_LENGTH + 1)

        unsigned int num_outputs = (line.size() / (NAME_LENGTH + 1)) - 1;

        unsigned int name_hash = hash_string(line.substr(0, NAME_LENGTH));
        fdbg << line.substr(0, NAME_LENGTH) << " : " << name_hash << "\n";
        name_map[name_hash] = {};
        for (unsigned int i = 0; i < num_outputs; i++) {
            name_map[name_hash].push_back(hash_string(line.substr(5 + i * (NAME_LENGTH + 1), NAME_LENGTH)));
            node_map[name_hash] = Node({name_hash});
        }
    }
    fdbg << "\n\n";

    f.close();

    // Make sure we add the output to the nodes (as it won't be in the initial list)
    unsigned int exit_name_hash = hash_string(EXIT_NAME);
    node_map[exit_name_hash] = Node({exit_name_hash});

    // Convert the name_map into a graph
    for (auto [name, outputs] : name_map) {
        for (unsigned int output : outputs) {
            node_map[name].outputs.push_back(output);
            node_map[output].inputs.push_back(name);
            node_map[name].num_outputs++;
        }
    }

    // Give each node a topological sort order
    topological_sort(node_map);

    return node_map;
}


uint64_t count_paths_between(std::unordered_map<unsigned int, Node> &graph, std::string start_name, std::string end_name) {

    fdbg << "\n\n";

    // Zero all node counts
    for (auto &[name, node] : graph) {
        node.paths_to_exit = 0;
        node.num_outputs = node.outputs.size();
    }

    // Traverse the graph in reverse order to create a dp solution
    // Assume there are no loops
    Node* exit_node = &graph[hash_string(end_name)];
    exit_node->paths_to_exit = 1;

    struct compare_nodes {
        auto operator()(const Node *a, const Node *b) const -> bool {
            return a->ordering > b->ordering;
        }
    };

    std::priority_queue<Node*, std::deque<Node*>, compare_nodes> q;
    std::unordered_set<unsigned int> queued;
    q.push(exit_node);
    unsigned int entrace_hash = hash_string(start_name);

    while (!q.empty()) {

        // Iterate through the nodes until we find one that doesn't need re-sorting
        Node *node = q.top();
        q.pop();

        fdbg << node->name << ":" << node->paths_to_exit << "\n";

        if (node->name == entrace_hash) {
            fdbg << "Paths from " << start_name << " to " << end_name << " : " << node->paths_to_exit;
            return node->paths_to_exit;
        }

        for (unsigned int input_hash : node->inputs) {
            Node* next = &graph[input_hash];
            next->paths_to_exit += node->paths_to_exit;
            next->num_outputs--;

            if (!queued.contains(next->name)) {
                q.push(next);
                queued.insert(next->name);
            }
        }
    }

    fdbg << "No paths between " << start_name << " and " << end_name << "\n";
    return 0;
}


uint64_t part1(std::string file_path) {
    auto graph = generate_graph(file_path);

    fdbg << "Outputs:\n";
    for (auto [name, node] : graph) {
        fdbg << name << ": ";
        for (unsigned int output : node.outputs) {
            fdbg << output << ", ";
        }
        fdbg << "\n";
    }


    fdbg << "\nInputs:\n";
    for (auto [name, node] : graph) {
        fdbg << name << ": ";
        for (unsigned int input : node.inputs) {
            fdbg << input << ", ";
        }
        fdbg << "\n";
    }


    return count_paths_between(graph, ENTRANCE_NAME, EXIT_NAME);
}


uint64_t part2(std::string file_path) {
    // Can there be any paths that encounter dac and fft in different orders? Or does one have to be strictly downstream of the other?
    // They have to be in a strict order, otherwise there would be loops
    // Therefore, we just need to determine which one is downstream of the other
    // Then we can count the paths between start -> first, first -> second, and second -> end
    // Multiplying these should then give the right answer

    auto graph = generate_graph(file_path);

    fdbg << "Outputs:\n";
    for (auto [name, node] : graph) {
        fdbg << name << ": ";
        for (unsigned int output : node.outputs) {
            fdbg << output << ", ";
        }
        fdbg << "\n";
    }

    // Determine which is downstream of the other
    std::string first = "dac", second = "fft";
    uint64_t paths_from_1_to_2 = count_paths_between(graph, first, second);
    if (paths_from_1_to_2 == 0) {
        std::swap(first, second);
        paths_from_1_to_2 = count_paths_between(graph, first, second);
    }

    return count_paths_between(graph, "svr", first) * paths_from_1_to_2 * count_paths_between(graph, second, EXIT_NAME);
}


int main(int argc, char *argv[]) {
    std::string file_path = get_file_path(argc, argv);
    fdbg << "Part 1:\n";
    std::cout << "Part 1 : " << part1(file_path) << "\n";
    fdbg << "\n\nPart 2:\n";
    std::cout << "Part 2 : " << part2(file_path) << "\n";
}
