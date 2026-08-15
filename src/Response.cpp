#include "Response.h"
#include "Node.h"

Response::Response(const std::stack<Node*>& path, const Event& event)
    : m_event(event) {}

Node* Response::GetNextNode()
{
    if (m_path.empty())
        return nullptr;

    auto node = m_path.top();
    m_path.pop();

    return node;
}

void Response::Send(std::unique_ptr<Response> msg, Node* destination)
{
    destination->ReceiveMessage(std::move(msg));
}

Event* Response::GetEvent()
{
    if (!m_path.empty())
        return nullptr;
    else
        return &m_event;
}
