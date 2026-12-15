#include "cfg.hpp"

#include <cstddef>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

AdjacencyList addEntryAndExit(AdjacencyList graph) {
    const Node start = "Start";
    const Node end = "End";

    NodeSet nodesWithPredecessors;
    for (const auto& [node, successors] : graph) {
        nodesWithPredecessors.insert(successors.begin(), successors.end());
    }
    for (const auto& node : nodesWithPredecessors) {
        graph.try_emplace(node);
    }

    if (graph.contains(start) || graph.contains(end)) {
        throw std::runtime_error("Start and End are reserved node identifiers");
    }

    NodeSet entryNodes;
    if (graph.empty()) {
        entryNodes.insert(end);
    }
    for (auto& [node, successors] : graph) {
        if (!nodesWithPredecessors.contains(node)) {
            entryNodes.insert(node);
        }
        if (successors.empty()) {
            successors.insert(end);
        }
    }

    graph.emplace(start, std::move(entryNodes));
    graph.try_emplace(end);
    return graph;
}

std::size_t commonDominator(std::size_t first, std::size_t second,
                            const std::vector<std::size_t>& parentIndex) {
    // A parent always comes earlier in the traversal. Move the later node up
    // until both paths meet at their nearest common ancestor.
    while (first != second) {
        if (first > second) {
            first = parentIndex[first];
        } else {
            second = parentIndex[second];
        }
    }
    return first;
}

DAG buildTree(const AdjacencyList& incoming, const std::vector<Node>& order) {
    AdjacencyList tree;
    tree.try_emplace(order.front());

    std::map<Node, std::size_t> indexByNode;
    indexByNode.emplace(order.front(), 0);
    std::vector<std::size_t> parentIndex(order.size());

    for (std::size_t index = 1; index < order.size(); ++index) {
        const auto& node = order[index];
        const auto& predecessors = incoming.at(node);
        auto predecessor = predecessors.begin();
        auto parent = indexByNode.at(*predecessor);

        for (++predecessor; predecessor != predecessors.end(); ++predecessor) {
            parent = commonDominator(parent, indexByNode.at(*predecessor), parentIndex);
        }

        parentIndex[index] = parent;
        indexByNode.emplace(node, index);
        tree.at(order[parent]).insert(node);
        tree.try_emplace(node);
    }

    return DAG(std::move(tree));
}

}

CFG::CFG(AdjacencyList adjacencyList)
    : graph_(addEntryAndExit(std::move(adjacencyList))) {}

DAG CFG::buildDominatorTree() const {
    return buildTree(graph_.getPredecessors(), graph_.getTopologicalOrder());
}

DAG CFG::buildPostdominatorTree() const {
    const auto& order = graph_.getTopologicalOrder();
    const std::vector<Node> reverseOrder(order.rbegin(), order.rend());
    return buildTree(graph_.getSuccessors(), reverseOrder);
}
