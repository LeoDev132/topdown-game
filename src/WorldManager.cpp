#include "WorldManager.h"
#include <SFML/Graphics/PrimitiveType.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/System/Vector2.hpp>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

void WorldManager::generateWorld(int seed, int size, int partSize)
{
    std::filesystem::create_directory("world");
    loadedWorld = std::vector<std::vector<int>>(partSize, std::vector<int>(partSize, 0));
    for(int i = 0; i < size; i++)
    {
        for(int j = 0 ; j < size; j++)
        {
            std::stringstream ss;
            ss <<"world/"<< j << "_" << i << ".prt";
            std::ofstream file(ss.str());
            if(file.good())
            {
                file << partSize << std::endl;
                for(int y = 0; y < partSize; y++)
                {
                    for(int x = 0; x < partSize; x++)
                    {
                        file << (x%2 == 0 ? 1 : 2) << std::endl;
                    }
                }
                file.close();
            }
            else
                std::cout << "world file could not be created" << std::endl;
        }
    }
}

bool WorldManager::saveWorld()
{
    return true;
}

bool WorldManager::loadWorldPart(int x, int y, int partCount, int partSize)
{
    int n = partCount * partSize;
    if(loadedWorld.size() != n)
        loadedWorld = std::vector<std::vector<int>>(n, std::vector<int>(n, 0));
    for(int i = 0; i < partCount; i++)
    {
        for(int j = 0; j < partCount; j++)
        {
            std::stringstream ss;
            ss << "world/" << x+j << "_" << y+i << ".prt";
            std::ifstream file(ss.str());
            int d = 0;
            if(file.good())
            {
                std::cout << "loading " << ss.str() << std::endl;
                file >> d;
                for(int c = 0; c < partSize*partSize; c++)
                    file >> loadedWorld[i*partSize+c/partSize][j*partSize+c%partSize];
            }
            else
            {
                std::cout <<"couldn't load " << ss.str() << std::endl;
            }
        }
    }

    worldDisplay = sf::VertexArray(sf::PrimitiveType::Triangles, n*n*6);
    float squareSize = 64;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            sf::Vector2f tl = {(x * partSize+j) * squareSize, (y*partSize+i) * squareSize};
            sf::Vector2f tr = tl + sf::Vector2f(squareSize, 0.f);
            sf::Vector2f bl = tl + sf::Vector2f(0.f, squareSize);
            sf::Vector2f br = bl + sf::Vector2f(squareSize, 0.f);
            int index = 6 * (j+i*n);
            worldDisplay[index].position = tl;
            worldDisplay[index+1].position = tr;
            worldDisplay[index+2].position = bl;
            worldDisplay[index+3].position = tr;
            worldDisplay[index+4].position = br;
            worldDisplay[index+5].position = bl;
            worldDisplay[index].color = colors[loadedWorld[i][j]];
            worldDisplay[index+1].color = colors[loadedWorld[i][j]];
            worldDisplay[index+2].color = colors[loadedWorld[i][j]];
            worldDisplay[index+3].color = colors[loadedWorld[i][j]];
            worldDisplay[index+4].color = colors[loadedWorld[i][j]];
            worldDisplay[index+5].color = colors[loadedWorld[i][j]];
        }
    }
    return true;
}

void WorldManager::draw(sf::RenderTarget* target)
{
    target->draw(worldDisplay);
}
