#include "Obstacle.h"
#include <cstdlib>

Obstacle::Obstacle()
{
	this->pipeSize = 50.f;
	this->pipeOne.setSize({ pipeSize, 100.f });
	this->pipeOne.setFillColor(sf::Color::Green);
	this->pipeTwo.setSize({ pipeSize, 100.f });
	this->pipeTwo.setFillColor(sf::Color::Green);
	this->positionPipeOne = { 0.f, 0.f };
	this->velocityPipeOne = { 0.f, 0.f };
	this->positionPipeTwo = { 0.f, 0.f };
	this->velocityPipeTwo = { 0.f, 0.f };
	this->speed = -300.f;
	this->spawnTime = 0.f;
	this->maxSpawnTime = 1.5f;
}

Obstacle::~Obstacle()
{

}

void Obstacle::update(float dt, sf::RenderWindow& window, float playerX)
{
	movement(dt, window);
	spawnManager(dt, window);

	for (size_t i = 0; i < pipeOnes.size(); ++i)
	{
		if (!pipeScored[i] && pipeOnes[i].getPosition().x + pipeOnes[i].getSize().x < playerX)
		{
			++score;
			pipeScored[i] = true;
		}
	}
}

void Obstacle::movement(float dt, sf::RenderWindow& window)
{
	for (size_t i = 0; i < pipeOnes.size();)
	{
		pipeOnes[i].move({ speed * dt, 0.f });
		pipeTwos[i].move({ speed * dt, 0.f });

		if (pipeOnes[i].getPosition().x + pipeOnes[i].getSize().x < 0.f)
		{
			pipeOnes.erase(pipeOnes.begin() + i);
			pipeTwos.erase(pipeTwos.begin() + i);
			pipeScored.erase(pipeScored.begin() + i);
		}
		else
		{
			++i;
		}
	}
}

void Obstacle::spawnObstacle(sf::RenderWindow& window)
{
	const float windowHeight = static_cast<float>(window.getSize().y);
	const float gapSize = 160.f;
	const float gapTop = 50.f + static_cast<float>(std::rand() % static_cast<int>(windowHeight - gapSize - 100.f));
	const float spawnX = static_cast<float>(window.getSize().x);

	pipeOne.setSize({ pipeSize, gapTop });
	pipeOne.setPosition({ spawnX, 0.f });
	pipeTwo.setSize({ pipeSize, windowHeight - gapTop - gapSize });
	pipeTwo.setPosition({ spawnX, gapTop + gapSize });

	positionPipeOne = pipeOne.getPosition();
	positionPipeTwo = pipeTwo.getPosition();
	pipeOnes.push_back(pipeOne);
	pipeTwos.push_back(pipeTwo);
	pipeScored.push_back(false);
}

void Obstacle::spawnManager(float dt, sf::RenderWindow& window)
{
	spawnTime += dt;

	if (spawnTime >= maxSpawnTime)
	{
		spawnObstacle(window);
		spawnTime -= maxSpawnTime;
	}
}

bool Obstacle::collides(const sf::FloatRect& playerBounds) const
{
	for (const auto& pipe : pipeOnes)
	{
		if (playerBounds.findIntersection(pipe.getGlobalBounds()))
			return true;
	}

	for (const auto& pipe : pipeTwos)
	{
		if (playerBounds.findIntersection(pipe.getGlobalBounds()))
			return true;
	}

	return false;
}

void Obstacle::render(sf::RenderTarget& target)
{
	for (const auto& pipe : pipeOnes)
		target.draw(pipe);

	for (const auto& pipe : pipeTwos)
		target.draw(pipe);
}

int Obstacle::getScore() const
{
	return score;
}

void Obstacle::reset()
{
	pipeOnes.clear();
	pipeTwos.clear();
	pipeScored.clear();
	spawnTime = 0.f;
	score = 0;
}
