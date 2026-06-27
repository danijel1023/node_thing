#pragma once

class Node;

class Message
{
public:
    Message() = default;
    virtual ~Message() = default;

    virtual bool Alive() const = 0;
};
