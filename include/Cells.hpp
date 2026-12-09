#ifndef CELL_HPP
#define CELL_HPP
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
enum CELL
{
    EMPTY,
    GRASS,
    SAND,
    WATER
};
const inline sf::Color GRASS_COL = sf::Color(1, 228, 41);
const inline sf::Color SAND_COL = sf::Color(255, 254, 167);
const inline sf::Color WATER_COL = sf::Color(31, 118, 255);
#endif
