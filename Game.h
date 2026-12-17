#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include "Player.h"
#include "Obstacle.h"

class Game
{
private:
	Player player;
	Obstacle obstacle;
	sf::Font font;
	sf::Text scoreText;

	sf::Font deathFont;
	sf::Text deathText;

	sf::RectangleShape resetButton;
	sf::Font resetFont;
	sf::Text resetText;

	int score;
	bool gameOver = false;

	void reset(sf::RenderWindow& window);
	void restartButton(sf::RenderWindow& window);

public:
	explicit Game(sf::RenderWindow& window);

	void update(float dt, sf::RenderWindow& window);
	void render(sf::RenderTarget& target);
};