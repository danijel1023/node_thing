#include "Utils.h"
#include "Stats.h"
#include "Network.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <memory>



std::shared_ptr<std::vector<char>> GetData(std::filesystem::path path);
std::shared_ptr<std::vector<Node>> ParseNodeData(std::shared_ptr<std::vector<char>> data);

int main(int argc, char* argv[])
{
    Utils::InitRandGen();
    auto nodes = ParseNodeData(GetData("resources/nodes.txt"));

    Network network(nodes);
    network.Run();

    Stats::printStats();
    Utils::DeinitRandGen();
    return 0;
}


std::shared_ptr<std::vector<char>> GetData(std::filesystem::path path)
{
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::shared_ptr<std::vector<char>> buffer = std::make_shared<std::vector<char>>(size);
    if (!file.read(buffer->data(), size))
        return {};

    return buffer;
}


std::shared_ptr<std::vector<Node>> ParseNodeData(std::shared_ptr<std::vector<char>> data)
{
    size_t buffIndex = 0;
    if (buffIndex >= data->size())
        return {};

    std::string line = Utils::GetLineFromBuffer(*data, buffIndex);
    int nodeCount = std::stoi(line);

    std::shared_ptr<std::vector<Node>> nodes = std::make_shared<std::vector<Node>>();
    nodes->reserve(nodeCount);

    for (int i = 0; i < nodeCount; i++)
    {
        line = Utils::GetLineFromBuffer(*data, buffIndex);
        size_t separator = line.find(',');

        int x = std::stoi(line.substr(0, separator));
        int y = std::stoi(line.substr(separator + 1));

        nodes->emplace_back(Position(x, y));
    }

    for (size_t nodeI = 0; nodeI < nodes->size(); nodeI++)
    {
        auto& node = nodes->at(nodeI);

        std::vector<Node*> nbrs;
        for (int nbrI = 0; nbrI < nodes->size(); nbrI++)
        {
            if (nbrI == nodeI)
                nbrI++;

            if (nbrI == nodes->size())
                break;

            Node& nbr = nodes->at(nbrI);
            if (nbr.pos.EuclidianDistance(node.pos) <= 15.0)
                nbrs.emplace_back(&nbr);
        }

        node.UpdateNeighbours(nbrs);
    }

    return nodes;
}
