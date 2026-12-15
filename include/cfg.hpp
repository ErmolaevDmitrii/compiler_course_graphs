#ifndef CFG_HPP
#define CFG_HPP

#include "dag.hpp"

class CFG {
public:
    explicit CFG(AdjacencyList adjacencyList);

    const DAG& getGraph() const noexcept {
        return graph_;
    }

    DAG buildDominatorTree() const;
    DAG buildPostdominatorTree() const;

private:
    DAG graph_;
};

#endif
