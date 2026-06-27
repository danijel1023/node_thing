#include "Network.h"
#include "ProgramParameters.h"
#include "Utils.h"

#include <set>

Network::Network(std::shared_ptr<std::vector<Node>> nodes)
    : m_nodes(nodes)
{
    std::set<Node*> echoNodes;

    while (echoNodes.size() < ProgramParameters::queryStartNodeCount)
    {
        Node* node = &m_nodes->at(m_nodes->size() * Utils::GetRand());
        if (!echoNodes.contains(node))
            echoNodes.emplace(node);
    }

    for (auto n: echoNodes)
        m_queryNodes.emplace_back(n);
}

void Network::Run()
{
    for (size_t i = 0; i < ProgramParameters::loopCount; i++)
        Step(i);
}

void Network::Step(size_t timeStamp)
{
    auto nodes = m_nodes.get();

    for (auto& n: *nodes)
        n.Update(timeStamp);

    for (auto& n: *nodes)
        n.FinishUpdate();


    if (m_queryTickCounter >= ProgramParameters::queryFireRate)
    {
        m_queryTickCounter = 0;

        int echoEventID = (int) (Utils::GetRand() * m_lastEventId);
        for (auto& node: m_queryNodes)
            node->CreateQuery(echoEventID, timeStamp);
    }


    for (auto& n: *nodes)
    {
        if (Utils::GetRand() < ProgramParameters::generateEvent / 100)
        {
            n.DetectEvent(Event(m_lastEventId, n.pos, timeStamp));
            m_lastEventId++;
        }
    }

    m_queryTickCounter++;
}
