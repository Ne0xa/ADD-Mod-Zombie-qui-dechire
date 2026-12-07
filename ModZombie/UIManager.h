#pragma once
#include <SFML/Graphics.hpp>


class UIManager {
public:
    struct Heart
    {
        sf::RectangleShape body;
        sf::CircleShape left, right;

        Heart()
        {
            body.setSize({ 10.f, 10.f });
            body.setOrigin({ 5.f, 5.f });
            body.setRotation(sf::degrees(45.f));

            for (auto* c : { &left, &right })
            {
                c->setRadius(5.f);
                c->setOrigin({ 5.f, 5.f });
            }
            for (sf::Shape* s : { (sf::Shape*)&body, (sf::Shape*)&left, (sf::Shape*)&right })
                s->setFillColor(sf::Color::Red);
        }

        void setPosition(sf::Vector2f p)
        {
            body.setPosition(p);
            left.setPosition(p + sf::Vector2f{ -3.54f, -3.54f });
            right.setPosition(p + sf::Vector2f{ 3.54f, -3.54f });
        }

        void draw(sf::RenderWindow& w)
        {
            w.draw(body);
            w.draw(left);
            w.draw(right);
        }
    };
	sf::Font font;
	sf::Text score;
	sf::Text nextWeapon;
	std::vector<Heart> hp;
	static UIManager* getInstance();
	void draw(sf::RenderWindow& window, int Score, std::string next);
private:
	static UIManager* instance;
	UIManager();

};