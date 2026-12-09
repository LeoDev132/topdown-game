#ifndef ENTITY_H
#define ENTITY_H
#include <SFML/Graphics.hpp>
class Entity
{
	public:
		Entity(sf::Vector2f position, float maxHealth, bool collision);
		void damage(float dmg);
		void move(sf::Vector2f offset);
		float getHealth();
		float getMaxHealth();
		sf::Vector2f getPosition();
		void draw(sf::RenderTarget* target);
		sf::RectangleShape sprite;
		bool getHasCollision();
		//void collisionCallback(Entity collider);
	private:
		sf::Vector2f position;
		float health;
		float maxHealth;
		bool collision;
};
#endif
