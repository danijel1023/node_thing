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
    std::vector<Node*> m_queryNodes;

    size_t m_queryTickCounter = 1;
    EventID m_lastEventId = 0;

    void Step(size_t timeStamp);
};
