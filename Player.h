#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

class Player
{
private:
	sf::CircleShape shape;

	float gravity;
	float jumpForce;
	sf::Vector2f position;
	sf::Vector2f velocity;
	sf::Vector2f windowSize;
	bool spaceWasPressed;

	void Movement(float dt);
	void collision();

public:
	Player(sf::RenderWindow& window);
	~Player();

	void update(float dt);
	void render(sf::RenderTarget& target);
	void reset();

	sf::FloatRect getBounds() const;
};