#pragma once
#include "Position.h"
#include "EventID.h"
#include "Event.h"
#include "Message.h"
#include "RoutingInfo.h"

#include <unordered_map>
#include <memory>
#include <queue>
#include <vector>


struct QueryInfo
{
    EventID id;
    size_t timeStamp;
};


class Node
{
public:
    Node(const Position& pos)
        : pos(pos) {}

    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;

    Node(Node&&) = default;
    Node& operator=(Node&&) = default;

    void DetectEvent(const Event& event);
    void CreateQuery(EventID id, size_t timeStamp);
    void ReceiveMessage(std::unique_ptr<Message> msg);

    void Update(size_t timeStamp);
    void FinishUpdate();

    void UpdateNeighbours(std::vector<Node*>& neighbours);
    Position pos;

    bool Busy() const;
    bool KnowsEvent(EventID id) const;

private:
    std::unordered_map<EventID, RoutingInfo> m_routingData;
    std::vector<QueryInfo> m_sentQueries;

    std::queue<std::unique_ptr<Message>> m_msgQueue;
    bool m_busy = false;

    std::vector<Event> m_events;
    std::vector<Node*> m_nbrs;

    bool HandleNotifier(std::unique_ptr<Message>& notifier);
    bool HandleQuery(std::unique_ptr<Message>& notifier);
    bool HandleResponse(std::unique_ptr<Message>& notifier);

    void SyncRoutingInfo(std::unordered_map<EventID, RoutingInfo>& routingData);
};
