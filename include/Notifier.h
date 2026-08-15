#pragma once
#include <memory>

#include "Message.h"
#include "ProgramParameters.h"
#include "EventID.h"
#include "RoutingInfo.h"

#include <set>
#include <unordered_map>

class Notifier : public Message
{
public:
    Notifier(Node* sender);
    bool Alive() const override;

    Node* GetNextNode(const std::vector<Node*>& nodes);
    static void Send(std::unique_ptr<Notifier> msg, Node* from, Node* destination);

    std::unordered_map<EventID, RoutingInfo> routingData;

private:
    size_t m_life = ProgramParameters::notifierLife;
    std::set<Node*> m_visited;
};
