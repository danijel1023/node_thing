#pragma once
#include "Message.h"

#include <stack>
#include <memory>

#include "Event.h"

class Response : public Message
{
public:
    Response(const std::stack<Node*>& path, const Event& event);
    bool Alive() const override { return true; }

    Node* GetNextNode();
    static void Send(std::unique_ptr<Response> msg, Node* destination);

    // Returns nullptr if the path stack is not empty, otherwise m_event address.
    Event* GetEvent();

private:
    std::stack<Node*> m_path;
    Event m_event;
};
