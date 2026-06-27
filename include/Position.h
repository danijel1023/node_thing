#pragma once
#include <cmath>

struct Position
{
    int x = 0;
    int y = 0;

    [[nodiscard]] double EuclidianDistance(const Position& p) const
    {
        int x = this->x - p.x;
        int y = this->y - p.y;

        return sqrt(x * x + y * y);
    }
};
