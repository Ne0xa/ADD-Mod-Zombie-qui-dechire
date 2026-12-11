#pragma once
#include <list>
#include <map>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "bullet.h"

class Ennemi;
class Player;
class GameManager
{
public:
	static GameManager* getInstance();
	std::list<Bullet> balles;
	std::list<Ennemi> ennemis;
	void update(float dt, sf::Vector2f v);
	void draw(sf::RenderWindow& window);
	void addScore(int score);
	int checkScore();
	void separateEnemies();
	void updateEnemies(float dt, std::map<unsigned int, Player>& players);
	sf::Vector2f checkCollide(const sf::CircleShape& a);
	bool isBossAlive();

	bool collides(const sf::CircleShape& a, const sf::CircleShape& b);
	sf::SoundBuffer buffer;
	std::vector<sf::Sound> sounds;
private:


	static GameManager* instance; 
	GameManager() = default;
	int score = 10000;
	bool hasUpdated = false;
	float targetTime = 5.f;
	sf::Vector2f targetPosition{ 960.f, 540.f };
	bool bossSpawned = false;
	int nextEventScore = 11000;
	void spawnWave();
	int playerCount = 1;
};

