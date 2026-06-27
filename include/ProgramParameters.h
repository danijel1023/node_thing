#pragma once
#include <vector>

struct ProgramParameters
{
    static inline size_t loopCount = 10'000;

    static inline size_t notifierLife = 45;
    static inline size_t queryLife = 50;
    static inline size_t queryFireRate = 400;
    static inline size_t queryStartNodeCount = 4;
    static inline size_t queryResendTimeout = queryLife * 8;

    static inline double generateNotifier = 50.0;
    static inline double generateEvent = 0.01;
    static inline double nodeNbrDistance = 15.0;
};
