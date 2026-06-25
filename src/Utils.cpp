#include "Utils.h"
#include <random>

namespace Utils
{
std::string GetLineFromBuffer(const std::vector<char>& buffer, size_t& buffIndex)
{
    size_t lastBuffIndex = buffIndex;
    while (buffIndex < buffer.size() && buffer.at(buffIndex) != '\n')
        buffIndex++;

    std::string line(buffer.data() + lastBuffIndex, buffIndex - lastBuffIndex);

    if (buffIndex < buffer.size() && buffer.at(buffIndex) == '\n')
        buffIndex++;

    return line;
}

static std::random_device* r = nullptr;
static std::default_random_engine* randomGenerator = nullptr;
static std::uniform_real_distribution<double>* uniform_dist = nullptr;


void InitRandGen()
{
    r = new std::random_device;
    randomGenerator = new std::default_random_engine((*r)());
    uniform_dist = new std::uniform_real_distribution<double>(0.0, 1.0);
}

void DeinitRandGen()
{
    delete uniform_dist;
    uniform_dist = nullptr;

    delete randomGenerator;
    randomGenerator = nullptr;

    delete r;
    r = nullptr;
}

double GetRand()
{
    return (*uniform_dist)(*randomGenerator);
}
}
