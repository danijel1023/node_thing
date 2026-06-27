#pragma once
#include "EventID.h"
#include "Message.h"
#include "ProgramParameters.h"
#include "RoutingInfo.h"

#include <vector>
#include <memory>
#include <stack>
#include <set>
#include <unordered_map>


class Query : public Message
{
public:
    Query(Node* sender);
    bool Alive() const override;

    Node* GetNextNode(const std::unordered_map<EventID, RoutingInfo>& routingTable,
                      const std::vector<Node*>& nodes);
    static void Send(std::unique_ptr<Query> msg, Node* destination);

private:
    std::set<Node*> m_visited;
    std::stack<Node*> m_path;

    size_t m_life = ProgramParameters::queryLife;
    EventID m_id;
};
