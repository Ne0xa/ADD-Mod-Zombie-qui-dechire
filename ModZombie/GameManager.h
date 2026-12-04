#pragma once
#include <list>
class bullet;
namespace sf { class RenderWindow; }

class GameManager
{
public:
	static GameManager* getInstance();
	std::list<bullet> balles;
	void update(float dt);
	void draw(sf::RenderWindow& window);
private:
	static GameManager* instance;
	GameManager() = default;


};

