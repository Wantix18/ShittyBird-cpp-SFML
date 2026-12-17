#include "Game.h"
#include <stdexcept>
#include <string>

namespace
{
	void centerText(sf::Text& text, float x, float y)
	{
		const sf::FloatRect bounds = text.getLocalBounds();
		text.setOrigin({
			bounds.position.x + bounds.size.x / 2.f,
			bounds.position.y + bounds.size.y / 2.f
			});
		text.setPosition({ x, y });
	}

	void centerResetText(sf::Text& text, float x, float y)
	{
		const sf::FloatRect bounds = text.getLocalBounds();
		text.setOrigin({
			bounds.position.x + bounds.size.x / 2.f,
			bounds.position.y + bounds.size.y / 2.f
			});
		text.setPosition({ x, y });
	}

	void centerResetButton(sf::RectangleShape& shape, float x, float y)
	{
		const sf::FloatRect bounds = shape.getLocalBounds();
		shape.setOrigin({
			bounds.position.x + bounds.size.x / 2.f,
			bounds.position.y + bounds.size.y / 2.f
			});
		shape.setPosition({ x, y });
	}
}

Game::Game(sf::RenderWindow& window)
	: player(window),
	scoreText(font, "Score: 0", 32),
	score(0), deathText(deathFont, "You Died", 50),
	resetText(resetFont, "Restart", 20)
{
	if (!font.openFromFile("Fonts/Arial.ttf"))
		throw std::runtime_error("Failed to load Fonts/Arial.ttf");

	if (!deathFont.openFromFile("Fonts/Arial.ttf"))
		throw std::runtime_error("Failed to load Fonts/Arial.ttf");

	if (!resetFont.openFromFile("Fonts/Arial.ttf"))
		throw std::runtime_error("Failed to load Fonts/Arial.ttf");

	scoreText.setFillColor(sf::Color::White);
	centerText(scoreText, static_cast<float>(window.getSize().x) / 2.f, 30.f);

	deathText.setFillColor(sf::Color::Red);
	centerText(deathText,
		static_cast<float>(window.getSize().x) / 2.f,
		static_cast<float>(window.getSize().y) / 2.f + 20.f);

	resetButton.setSize({ 200.f, 80.f });
	resetButton.setFillColor(sf::Color::White);
	centerResetButton(resetButton,
		static_cast<float>(window.getSize().x) / 2.f,
		static_cast<float>(window.getSize().y) / 2.f + 110.f);

	resetText.setFillColor(sf::Color::Black);
	centerResetText(resetText, resetButton.getPosition().x, resetButton.getPosition().y);
}

void Game::update(float dt, sf::RenderWindow& window)
{
	if (gameOver)
	{
		restartButton(window);

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
			reset(window);
		return;
	}

	player.update(dt);
	obstacle.update(dt, window, player.getBounds().position.x);
	score = obstacle.getScore();

	if (obstacle.collides(player.getBounds()))
		gameOver = true;

	scoreText.setString("Score: " + std::to_string(score));
	centerText(scoreText, static_cast<float>(window.getSize().x) / 2.f, 30.f);
}

void Game::reset(sf::RenderWindow& window)
{
	player.reset();
	obstacle.reset();
	score = 0;
	gameOver = false;
	scoreText.setString("Score: 0");
	centerText(scoreText, static_cast<float>(window.getSize().x) / 2.f, 30.f);
}

void Game::restartButton(sf::RenderWindow& window)
{
	const sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

	if (resetButton.getGlobalBounds().contains(mousePosition))
	{
		resetButton.setFillColor(sf::Color(200, 200, 200));
		resetText.setFillColor(sf::Color::Black);

		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
		{
			reset(window);
		}
	}
	else
	{
		resetButton.setFillColor(sf::Color::White);
		resetText.setFillColor(sf::Color::Black);
	}
}

void Game::render(sf::RenderTarget& target)
{
	player.render(target);
	obstacle.render(target);
	target.draw(scoreText);
	if (gameOver)
	{
		target.draw(deathText);
		target.draw(resetButton);
		target.draw(resetText);
	}
}
