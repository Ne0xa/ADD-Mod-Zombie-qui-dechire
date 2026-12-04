#pragma once
#include <list>
class Bullet;
namespace sf { class RenderWindow; }
class Ennemi;

class GameManager
{
public:
	static GameManager* getInstance();
	std::list<Bullet> balles;
	std::list<Ennemi> ennemis;
	void update(float dt);
	void draw(sf::RenderWindow& window);
	void addScore(int score);
	int checkScore();
private:
	static GameManager* instance;
	GameManager() = default;
	int score;
	bool hasUpdated = false;

};

