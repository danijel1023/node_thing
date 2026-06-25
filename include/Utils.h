#pragma once
#include <string>
#include <vector>

namespace Utils
{
void InitRandGen();
void DeinitRandGen();
double GetRand();

std::string GetLineFromBuffer(const std::vector<char>& buffer, size_t& buffIndex);
}
