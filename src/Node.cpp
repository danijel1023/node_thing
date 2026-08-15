#include "Node.h"
#include "ProgramParameters.h"
#include "Stats.h"
#include "Notifier.h"
#include "Query.h"
#include "Response.h"
#include "Utils.h"

void Node::UpdateNeighbours(std::vector<Node*>& neighbours) { m_nbrs = neighbours; }
bool Node::Busy() const { return m_busy; }
bool Node::KnowsEvent(EventID id) const { return m_routingData.contains(id); }

void Node::DetectEvent(const Event& event)
{
    Stats::eventsCreated++;
    m_events.emplace_back(event);

    if (Utils::GetRand() < ProgramParameters::generateNotifier / 100.0)
    {
        auto notifier = std::make_unique<Notifier>(this);
        Stats::notifiersCreated++;

        m_routingData.emplace(event.id, RoutingInfo(nullptr, 0));

        SyncRoutingInfo(notifier->routingData);
        m_msgQueue.emplace(std::move(notifier));
    }
}

void Node::CreateQuery(EventID id, size_t timeStamp)
{
    Stats::queriesCreated++;
    m_sentQueries.emplace_back(id, timeStamp);
    m_msgQueue.emplace(std::make_unique<Query>(this, id));
}

void Node::ReceiveMessage(std::unique_ptr<Message> msg)
{
    m_msgQueue.emplace(std::move(msg));
    m_busy = true;
}

void Node::FinishUpdate()
{
    m_busy = false;
}

void Node::SyncRoutingInfo(std::unordered_map<EventID, RoutingInfo>& routingData)
{
    for (auto [eventID, info] : routingData)
    {
        auto it = m_routingData.find(eventID);

        if (it == m_routingData.end())
            m_routingData.emplace(eventID, info);
        else if (it->second.distance > info.distance)
            m_routingData.at(eventID) = info;
    }

    for (auto [eventID, info] : m_routingData)
    {
        auto it = routingData.find(eventID);

        if (it == routingData.end())
            routingData.emplace(eventID, info);
        else if (it->second.distance > info.distance)
            routingData.at(eventID) = info;
    }
}


void Node::Update(size_t timeStamp)
{
    if (m_busy)
        return;

    for (size_t i = 0; i < m_sentQueries.size(); i++)
    {
        QueryInfo query = m_sentQueries[i];
        if (query.timeStamp + ProgramParameters::queryResendTimeout >= timeStamp)
        {
            m_msgQueue.emplace(std::make_unique<Query>(this, query.id));
            Stats::queriesCreated++;

            m_sentQueries.erase(m_sentQueries.begin() + i);
            i--;
        }
    }

    if (m_msgQueue.empty())
        return;

    std::unique_ptr<Message>& msgPtr = m_msgQueue.front();

    bool shouldPop;
    if (dynamic_cast<Notifier*>(msgPtr.get()))
        shouldPop = HandleNotifier(msgPtr);
    else if (dynamic_cast<Query*>(msgPtr.get()))
        shouldPop = HandleQuery(msgPtr);
    else if (dynamic_cast<Response*>(msgPtr.get()))
        shouldPop = HandleResponse(msgPtr);

    else
    {
        std::cerr << "[ERROR]: Unable to cast the message!" << std::endl;
        shouldPop = true;
    }

    if (shouldPop)
        m_msgQueue.pop();
}

bool Node::HandleNotifier(std::unique_ptr<Message>& msg)
{
    if (!msg->Alive())
    {
        Stats::notifiersDied++;
        return true;
    }

    Node* next = static_cast<Notifier*>(msg.get())->GetNextNode(m_nbrs);
    if (next->Busy())
        return false;

    m_busy = true;

    auto notifier = std::unique_ptr<Notifier>(static_cast<Notifier*>(msg.release()));
    SyncRoutingInfo(notifier->routingData);
    Notifier::Send(std::move(notifier), this, next);

    return true;
}

bool Node::HandleQuery(std::unique_ptr<Message>& msg)
{
    if (!msg->Alive())
    {
        Stats::queriesDied++;
        return true;
    }

    Node* next = static_cast<Query*>(msg.get())->GetNextNode(m_routingData, m_nbrs);
    if (next && next->Busy())
        return false;

    m_busy = true;

    auto query = std::unique_ptr<Query>(static_cast<Query*>(msg.release()));

    // 'this' is not the node with asked event
    if (next)
    {
        Query::Send(std::move(query), next);
        return true;
    }

    // 'this' detected the queried event
    for (auto& event : m_events)
    {
        if (event.id == query->GetEventID())
        {
            std::unique_ptr<Response> response = std::make_unique<Response>(query->GetPath(), event);
            m_msgQueue.emplace(std::move(response));

            Stats::responsesCreated++;
            return true;
        }
    }

    // INTERNAL ERROR - should never happen!
    std::cerr <<
        "[ERROR] 'this' contains the EventID in the routing table with distance 0 but doesn't have the event."
        << std::endl;
    return true;
}

bool Node::HandleResponse(std::unique_ptr<Message>& msg)
{
    Node* next = static_cast<Response*>(msg.get())->GetNextNode();
    if (next && next->Busy())
        return false;

    m_busy = true;
    auto response = std::unique_ptr<Response>(static_cast<Response*>(msg.release()));

    if (next)
    {
        Response::Send(std::move(response), next);
        return true;
    }

    Event* event = response->GetEvent();
    std::cout << "Event queried: id=" << event->id
        << ", pos=[" << event->pos.x << "," << event->pos.y << "], timeStamp=" << event->timeStamp << std::endl;


    for (size_t i = 0; i < m_sentQueries.size(); i++)
    {
        QueryInfo query = m_sentQueries[i];
        if (query.id == event->id)
        {
            m_sentQueries.erase(m_sentQueries.begin() + i);
            break;
        }
    }

    Stats::responsesReceived++;
    return true;
}
