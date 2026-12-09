#ifndef WORLDMANAGER_H
#define WORLDMANAGER_H
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <vector>
#include "Biome.h"
#include "Cells.hpp"
class WorldManager
{
    public:
        void generateWorld(int seed, int size, int partSize);
        bool saveWorld();
        bool loadWorldPart(int x, int y, int partCount, int partSize);
        void draw(sf::RenderTarget* target);
    private:
        sf::Vector2i loadedWorldTopLeft;
        std::vector<std::vector<int>> loadedWorld;
        std::vector<sf::Vector2i> unsavedParts;
        sf::VertexArray worldDisplay;
        std::vector<sf::Color> colors = {GRASS_COL, SAND_COL, WATER_COL};
        const std::vector<Biome> biomes = {
            {GRASS, 300},
            {SAND, 100}
        };
};
#endif
