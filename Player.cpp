#include "Player.h"

Player::Player(sf::RenderWindow& window)
	: gravity(1200.f),
	jumpForce(450.f),
	position(0.f, 0.f),
	velocity(0.f, 0.f),
	windowSize(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)),
	spaceWasPressed(false)
{
	shape.setRadius(25.f);
	shape.setFillColor(sf::Color::Yellow);
	position = {
		static_cast<float>(window.getSize().x) / 2.f - shape.getRadius() * 2.f,
		static_cast<float>(window.getSize().y) / 2.f - shape.getRadius() * 4.f
	};
	shape.setPosition(position);
}

Player::~Player()
{

}

void Player::update(float dt)
{
	Movement(dt);
	collision();
}

void Player::Movement(float dt)
{
	const bool spaceIsPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);
	if (spaceIsPressed && !spaceWasPressed)
		velocity.y = -jumpForce;

	spaceWasPressed = spaceIsPressed;
	velocity.y += gravity * dt;
	position.y += velocity.y * dt;
	shape.setPosition(position);
}

void Player::collision()
{
	const float diameter = shape.getRadius() * 2.f;
	const float rightEdge = windowSize.x - diameter;
	const float bottomEdge = windowSize.y - diameter;

	if (position.x < 0.f)
		position.x = 0.f;
	else if (position.x > rightEdge)
		position.x = rightEdge;

	if (position.y < 0.f)
	{
		position.y = 0.f;
		velocity.y = 0.f;
	}

	shape.setPosition(position);
}

void Player::reset()
{
	position = {
		windowSize.x / 2.f - shape.getRadius() * 2.f,
		windowSize.y / 2.f - shape.getRadius() * 4.f
	};
	velocity = { 0.f, 0.f };
	spaceWasPressed = false;
	shape.setPosition(position);
}

sf::FloatRect Player::getBounds() const
{
	return this->shape.getGlobalBounds();
}

void Player::render(sf::RenderTarget& target)
{
	target.draw(this->shape);
}