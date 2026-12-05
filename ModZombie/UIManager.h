#pragma once
#include <SFML/Graphics.hpp>


class UIManager {
public:
	sf::Font font;
	sf::Text score;
	static UIManager* getInstance();
	void draw(sf::RenderWindow& window, int Score);
private:
	static UIManager* instance;
	UIManager();

};