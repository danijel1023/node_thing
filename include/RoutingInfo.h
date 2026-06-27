#pragma once
#include <stddef.h>

class Node;

struct RoutingInfo
{
    Node* next;
    size_t distance;
};
