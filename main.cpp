#include "cfg.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    try {
        const CFG cfg(DAG::readAdjacencyList(argv[1]));
        const auto& graph = cfg.getGraph();

        const auto dominatorTree = cfg.buildDominatorTree();
        const auto postdominatorTree = cfg.buildPostdominatorTree();

        graph.exportGraphviz("cfg.dot");
        dominatorTree.exportGraphviz("dominators.dot");
        postdominatorTree.exportGraphviz("postdominators.dot");

        std::cout << "Topological order:\n";
        for (const auto& node : graph.getTopologicalOrder()) {
            std::cout << node << ' ';
        }
        std::cout << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
