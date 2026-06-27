#include "Query.h"
#include "Node.h"
#include "Utils.h"


Query::Query(Node* sender, EventID id)
    : m_id(id)
{
    m_visited.emplace(sender);
    m_path.emplace(sender);
}

bool Query::Alive() const { return m_life > 0; }
EventID Query::GetEventID() const { return m_id; }
std::stack<Node*> Query::GetPath() { return m_path; }

Node* Query::GetNextNode(const std::unordered_map<EventID, RoutingInfo>& routingTable,
                         const std::vector<Node*>& nodes) const
{
    auto it = routingTable.find(m_id);
    if (it != routingTable.end())
        return it->second.next;


    std::vector<Node*> candidates;

    for (size_t i = 0; i < nodes.size(); i++)
    {
        if (!m_visited.contains(nodes[i]))
        {
            candidates.emplace_back(nodes[i]);
        }
    }

    if (!candidates.empty())
        return candidates[Utils::GetRand() * candidates.size()];
    else
        return nodes[Utils::GetRand() * nodes.size()];
}

void Query::Send(std::unique_ptr<Query> msg, Node* destination)
{
    if (msg->m_life == 0)
        return;

    if (!destination->KnowsEvent(msg->m_id))
        msg->m_life--;

    msg->m_visited.emplace(destination);
    msg->m_path.emplace(destination);
    destination->ReceiveMessage(std::move(msg));
}
