#pragma once
#include <iostream>

struct Stats
{
    inline static size_t eventsCreated = 0;
    inline static size_t notifiersCreated = 0;
    inline static size_t notifiersDied = 0;
    inline static size_t queriesCreated = 0;
    inline static size_t queriesDied = 0;
    inline static size_t responsesCreated = 0;
    inline static size_t responsesReceived = 0;


    static void printStats()
    {
        std::cout << "Collected statistics:" << std::endl;
        std::cout << " -> Events Created: " << eventsCreated << std::endl;
        std::cout << " -> Notifiers Created: " << notifiersCreated << std::endl;
        std::cout << " -> Notifiers Died: " << notifiersDied << std::endl;
        std::cout << " -> Queries Created: " << queriesCreated << std::endl;
        std::cout << " -> Queries Died: " << queriesDied << std::endl;
        std::cout << " -> Responses Created: " << responsesCreated << std::endl;
        std::cout << " -> Responses Received: " << responsesReceived << std::endl;
        std::cout << "Calculated statistics:" << std::endl;
        std::cout << " -> Queries in network: " << (queriesCreated - queriesDied) << std::endl;
        std::cout << " -> Responses in network: " << (responsesCreated - responsesReceived) << std::endl;
        std::cout << " -> Notifiers in network: " << (notifiersCreated - notifiersDied) << std::endl;
    }
};
