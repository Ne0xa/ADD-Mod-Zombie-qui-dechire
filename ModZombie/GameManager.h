#pragma once
#include <list>
class Bullet;
namespace sf { class RenderWindow; }

class GameManager
{
public:
	static GameManager* getInstance();
	std::list<Bullet> balles;
	void update(float dt);
	void draw(sf::RenderWindow& window);
private:
	static GameManager* instance;
	GameManager() = default;


};

