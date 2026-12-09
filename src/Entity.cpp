#include "Entity.h"
#include <iostream>

Entity::Entity(sf::Vector2f position, float maxHealth, bool collision)
{
	std::cout << "Entity Init" << std::endl;
	this->position = position;
	this->maxHealth = maxHealth;
	this->health = this->maxHealth;
	this->sprite = sf::RectangleShape();
}

void Entity::damage(float dmg)
{
	this->health -= dmg;
	if(this->health < 0) this->health = 0;
}

void Entity::move(sf::Vector2f offset)
{
	this->position += offset;
}

float Entity::getHealth()
{
	return this->health;
}

float Entity::getMaxHealth()
{
	return this->maxHealth;
}

void Entity::draw(sf::RenderTarget* target)
{
	this->sprite.setPosition(position);
	target->draw(this->sprite);
}

sf::Vector2f Entity::getPosition()
{
	return position;
}

bool Entity::getHasCollision()
{
    return collision;
}
