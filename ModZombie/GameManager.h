#pragma once
#include <list>
#include <SFML/Graphics.hpp>
class Bullet;
class Ennemi;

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
	sf::Vector2f checkCollide(const sf::CircleShape& a);
private:
	bool collides(const sf::CircleShape& a, const sf::CircleShape& b);
	static GameManager* instance; 
	GameManager() = default;
	int score = 0;

	bool hasUpdated = false;

};

