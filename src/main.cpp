#include "Utils.h"
#include "Stats.h"

#include <filesystem>
#include <fstream>

#include <iostream>
#include <vector>


int main(int argc, char* argv[])
{
    Utils::InitRandGen();
    std::filesystem::path path =
            "../../resources/nodes.txt";

    std::ifstream file(path, std::ios::binary | std::ios::ate);
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<char> buffer(size);
    if (!file.read(buffer.data(), size))
        return -1;

    auto nodes = ParseData(buffer);
    Network net(nodes);
    int retVal = net.Run();

    Stats::printStats();
    Utils::DeinitRandGen();
    return retVal;
}
