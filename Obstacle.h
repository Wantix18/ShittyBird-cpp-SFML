#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>

class Obstacle
{
private:
	sf::RectangleShape pipeOne;
	sf::RectangleShape pipeTwo;

	float speed;
	sf::Vector2f positionPipeOne;
	sf::Vector2f velocityPipeOne;

	sf::Vector2f positionPipeTwo;
	sf::Vector2f velocityPipeTwo;

	float spawnTime;
	float maxSpawnTime;
	float pipeSize;

	std::vector<sf::RectangleShape> pipeOnes;
	std::vector<sf::RectangleShape> pipeTwos;
	std::vector<bool> pipeScored;
	int score = 0;

	void spawnObstacle(sf::RenderWindow& window);
	void spawnManager(float dt, sf::RenderWindow& window);
	void movement(float dt, sf::RenderWindow& window);

public:
	Obstacle();
	~Obstacle();

	void update(float dt, sf::RenderWindow& window, float playerX);
	void render(sf::RenderTarget& target);
	int getScore() const;
	bool collides(const sf::FloatRect& playerBounds) const;
	void reset();
};