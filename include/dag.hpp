#ifndef DAG_HPP
#define DAG_HPP

#include <map>
#include <set>
#include <string>
#include <vector>

using Node          = std::string;
using NodeSet       = std::set<Node>;
using AdjacencyList = std::map<Node, NodeSet>;

class DAG {
public:
    explicit DAG(AdjacencyList successors);

    const AdjacencyList& getSuccessors() const noexcept;
    const AdjacencyList& getPredecessors() const noexcept;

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