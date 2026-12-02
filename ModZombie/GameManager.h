#pragma once
#include <list>
class bullet;

class GameManager
{
public:
	static GameManager* getInstance();
	std::list<bullet> balles;
private:
	static GameManager* instance;
	GameManager() = default;


};

