#ifndef ENTITY_H
#define ENTITY_H
#include <SFML/Graphics.hpp>
class Entity
{
	public:
		Entity(sf::Vector2f position, float maxHealth);
		void damage(float dmg);
		void move(sf::Vector2f offset);
		float getHealth();
		float getMaxHealth();
		sf::Vector2f getPosition();
		void draw(sf::RenderTarget* target);
		sf::RectangleShape sprite;
	private:
		sf::Vector2f position;
		float health;
		float maxHealth;
};
#endif
