#include <SFML/Window/Event.hpp>
#include <iostream>
#include <cstdlib>
#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include "Player.h"
#include "WorldManager.h"

int main()
{
	Player player(sf::Vector2f(256, 256), 100.f);
	sf::Clock deltaClock;
	sf::RenderWindow window(sf::VideoMode({512, 512}), "Game");
	float dt = 1/60.f;
	window.setFramerateLimit(60);
	window.setVerticalSyncEnabled(true);
	WorldManager wm;
	wm.generateWorld(0, 10, 32);
	wm.loadWorldPart(0, 0, 2, 32);
	while(window.isOpen())
	{
		while(std::optional<sf::Event> e = window.pollEvent())
		{
			if(e->is<sf::Event::Closed>())
				window.close();
			player.processInput(e);
		}
		player.update({dt, sf::Mouse::getPosition(window), &window});
		window.clear(sf::Color::Black);
		    wm.draw(&window);
			player.draw(&window);
		window.display();
		dt = deltaClock.restart().asSeconds();
	}
	return 0;
}
