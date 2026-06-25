#pragma once
#include <memory>

class Node;

class Message
{
public:
    Message(std::weak_ptr<Node> sender);

private:
    std::weak_ptr<Node> m_sender;
};
