#ifndef DAG_HPP
#define DAG_HPP

#include <map>
#include <set>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <queue>
#include <stdexcept>
#include <utility>

using Node          = std::string;
using NodeSet       = std::set<Node>;
using AdjacencyList = std::map<Node, NodeSet>;

class DAG {
public:
    DAG(
        AdjacencyList successors
    )
        : successors_(std::move(successors))
    {
        buildPredecessors();
        topologicalSort();
    }

    const AdjacencyList&
    DAG::getSuccessors() const noexcept {
        return successors_;
    }

    const AdjacencyList&
    DAG::getPredecessors() const noexcept {
        return predecessors_;
    }

    const std::vector<Node>&
    DAG::getTopologicalOrder() const noexcept {
        return topologicalOrder_;
    }

    const std::vector<Node>& getTopologicalOrder() const noexcept;

    void exportGraphviz(const std::string& filename) const;

    static AdjacencyList readAdjacencyList(
        const std::string& filename
    );

private:
    AdjacencyList successors_;
    AdjacencyList predecessors_;

    std::vector<Node> topologicalOrder_;

    void buildPredecessors();
    void topologicalSort();
};

#endif