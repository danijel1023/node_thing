#include "Notifier.h"

#include "Node.h"
#include "Utils.h"

Notifier::Notifier(Node* sender)
    : Message(sender)
{
    m_visited.emplace(sender);
}

bool Notifier::Alive()
{
    return m_life > 0;
}

Node* Notifier::GetNextNode(const std::vector<Node*>& nodes)
{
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

void Notifier::Send(std::unique_ptr<Notifier> msg, Node* destination)
{
    if (msg->m_life == 0)
        return;

    msg->m_life--;
    msg->m_visited.emplace(destination);
    destination->ReceiveMessage(std::move(msg));
}
