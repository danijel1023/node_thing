#pragma once
#include "EventID.h"
#include "Position.h"

struct Event
{
    const EventID id = -1;
    const Position pos;
    const size_t timeStamp;

    Event(EventID id, Position pos, size_t timeStamp)
        : id(id), pos(pos), timeStamp(timeStamp) {}
};
