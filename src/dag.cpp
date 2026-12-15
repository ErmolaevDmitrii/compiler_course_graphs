#include "dag.hpp"

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <utility>

DAG::DAG(AdjacencyList successors)
    : successors_(std::move(successors)) {
    buildPredecessors();
    topologicalSort();
}

AdjacencyList DAG::readAdjacencyList(const std::string& filename) {
    std::ifstream file(filename);
    if (!file || std::filesystem::is_directory(filename)) {
        throw std::runtime_error("Cannot open input file: " + filename);
    }

    AdjacencyList graph;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream row(line);
        Node node;
        if (!(row >> node)) {
            continue;
        }

        auto& successors = graph[node];
        for (Node successor; row >> successor;) {
            successors.insert(successor);
            graph.try_emplace(successor);
        }
    }

    if (file.bad() || !file.eof()) {
        throw std::runtime_error("Cannot read input file: " + filename);
    }
    return graph;
}

void DAG::buildPredecessors() {
    for (const auto& [node, successors] : successors_) {
        predecessors_.try_emplace(node);
        for (const auto& successor : successors) {
            predecessors_[successor].insert(node);
        }
    }

    for (const auto& [node, predecessors] : predecessors_) {
        successors_.try_emplace(node);
    }
}

void DAG::topologicalSort() {
    std::map<Node, std::size_t> inDegree;
    std::queue<Node> ready;
    topologicalOrder_.reserve(successors_.size());

    for (const auto& [node, predecessors] : predecessors_) {
        inDegree[node] = predecessors.size();
        if (predecessors.empty()) {
            ready.push(node);
        }
    }

    while (!ready.empty()) {
        Node node = ready.front();
        ready.pop();

        topologicalOrder_.push_back(node);

        for (const auto& successor : successors_.at(node)) {
            if (--inDegree.at(successor) == 0) {
                ready.push(successor);
            }
        }
    }

    if (topologicalOrder_.size() != successors_.size()) {
        throw std::runtime_error("Graph contains a cycle");
    }
}

void DAG::exportGraphviz(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        throw std::runtime_error("Cannot create output file: " + filename);
    }

    file << "digraph G {\n"
            "    rankdir=TB;\n"
            "    node [shape=box, style=rounded];\n";

    for (const auto& [node, successors] : successors_) {
        file << "    " << std::quoted(node) << ";\n";

        for (const auto& successor : successors) {
            file << "    " << std::quoted(node) << " -> " << std::quoted(successor) << ";\n";
        }
    }

    file << "}\n";
    file.close();
    if (!file) {
        throw std::runtime_error("Cannot write output file: " + filename);
    }
}
