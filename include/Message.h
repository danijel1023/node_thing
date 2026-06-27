#pragma once

class Node;

class Message
{
public:
    Message(Node* sender);
    virtual ~Message() = default;

    virtual bool Alive() = 0;

private:
    Node* m_sender;
};
