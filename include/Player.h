#ifndef PLAYER_H
#define PLAYER_H
#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "PlayerUpdateContext.h"
#include <vector>
#include <optional>

class Player : public Entity
{
	public:
		Player(sf::Vector2f position, float maxHealth);
		void processInput(std::optional<sf::Event> e);
		void update(PlayerUpdateContext ctx);
	private:
		std::vector<sf::Keyboard::Key> heldKeys;
		float moveSpeed = 100.f;
		sf::View camera;
};
#endif
