#pragma once
#include <vector>

#include "Node.h"

class Network
{
public:
    explicit Network(std::shared_ptr<std::vector<Node>> nodes);
    void Run();

private:
    std::shared_ptr<std::vector<Node>> m_nodes;

    void Step(size_t timeStamp);
};
