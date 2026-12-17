#include "Game.h"

int main()
{
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "My Fourth Game");
	float dt;
	Game game(window);
	sf::Clock clock;

	while (window.isOpen())
	{
		dt = clock.restart().asSeconds();

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}
		game.update(dt, window);

		window.clear();

		game.render(window);

		window.display();
	}

	return 0;
}