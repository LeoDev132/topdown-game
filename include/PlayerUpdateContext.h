#ifndef PLAYERUPDATECONTEXT_H
#define PLAYERUPDATECONTEXT_H
#include <SFML/Graphics.hpp>
struct PlayerUpdateContext
{
	float dt;
	sf::Vector2i mousePos;
	sf::RenderWindow* window;
};
#endif
