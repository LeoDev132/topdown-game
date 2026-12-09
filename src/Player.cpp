#include "Player.h"
#include "PlayerUpdateContext.h"
#include <iostream>
#include <algorithm>
#include <optional>
#include <cmath>

Player::Player(sf::Vector2f position, float maxHealth)
:Entity(position, maxHealth, true)
{
	std::cout << "Player Init" << std::endl;
	this->sprite.setSize({50.f, 50.f});
	this->sprite.setOrigin({25.f, 25.f});
	this->sprite.setFillColor(sf::Color::White);
}

void Player::processInput(std::optional<sf::Event> e)
{
	if(e->is<sf::Event::Resized>())
	{
		sf::Vector2f size = (sf::Vector2f)e->getIf<sf::Event::Resized>()->size;
		camera = sf::View(getPosition(), {size.x, size.y});
	}
	if(e->is<sf::Event::KeyPressed>())
	{
		sf::Keyboard::Key k = e->getIf<sf::Event::KeyPressed>()->code;
		if(std::find(heldKeys.begin(), heldKeys.end(), k) == heldKeys.end())
			heldKeys.push_back(k);
	}
	else if(e->is<sf::Event::KeyReleased>())
	{
		sf::Keyboard::Key k = e->getIf<sf::Event::KeyReleased>()->code;
		auto it = std::find(heldKeys.begin(), heldKeys.end(), k);
		if(it != heldKeys.end())
			heldKeys.erase(it);
	}
}

void Player::update(PlayerUpdateContext ctx)
{
	sf::Vector2i screenPos = ctx.window->mapCoordsToPixel(getPosition());
	sf::Vector2f diff = (sf::Vector2f)(ctx.mousePos - screenPos);
	float l = diff.length();
	if(l != 0) diff = diff.normalized();
	l /= 10.f;
	if(l > 50) l = 50;
	camera.setCenter(getPosition() + diff * l);
	ctx.window->setView(camera);
	this->sprite.setRotation(sf::radians(atan2(diff.y, diff.x)));
	sf::Vector2f movement = {0, 0};
	for(auto& k: heldKeys)
	{
		switch(k)
		{
			case(sf::Keyboard::Key::Q):
				movement += sf::Vector2f(-1, 0);
				break;
			case(sf::Keyboard::Key::D):
				movement += sf::Vector2f(1, 0);
				break;
			case(sf::Keyboard::Key::Z):
				movement += sf::Vector2f(0, -1);
				break;
			case(sf::Keyboard::Key::S):
				movement += sf::Vector2f(0, 1);
				break;
			default:
				break;
		}
	}
	if(movement.length() > 0)
		movement = movement.normalized();
	move(movement * ctx.dt * moveSpeed);

}
