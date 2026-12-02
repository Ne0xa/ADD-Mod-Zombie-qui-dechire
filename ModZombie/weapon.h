#pragma once
#include <SFML/Graphics.hpp>
#include <utility>

class weapon
{
public:
	weapon(sf::Vector2f size, sf::Vector2f weaponOffset, float cd, float dmg,
		sf::Color color, sf::Vector2f parentOrigin)
		: weaponOffset(weaponOffset), cd(cd), dmg(dmg)
	{
		shape.setSize(size);
		shape.setFillColor(color);
		shape.setOrigin({ -weaponOffset.x, -weaponOffset.y });
		shape.setPosition(parentOrigin);
		//bulletOffset = Vector2f({ -weaponOffset.x + shape.getSize().x,-weaponOffset.y});
	}
	virtual void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin) = 0;
	sf::RectangleShape shape;

private:
	sf::Vector2f bulletOffset;
	float cd;
	float dmg;
	sf::Vector2f scale;
	sf::Vector2f weaponOffset;
};



class Pistolet :public weapon 
{
public:
	 void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin) override;
	 sf::RectangleShape shape;
	 Pistolet(sf::Color color, sf::Vector2f parentOrigin)
		 : weapon({ 20.f, 4.f }, { 0.f, 10.f }, 1.5f, 40.f, color, parentOrigin) 
	 {

	 };


private:
	sf::Vector2f bulletOffset;
	float cd = 1.5f;
	float dmg = 40;
	sf::Vector2f scale;
	sf::Vector2f weaponOffset = sf::Vector2f({10,0});
};



class Shotgun :public weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin) override;
	sf::RectangleShape shape;

private:
	sf::Vector2f bulletOffset;
	float cd = 2;
	float dmg = 30;
	sf::Vector2f scale;
	sf::Vector2f weaponOffset;
};



class MP5 :public weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin) override;
	sf::RectangleShape shape;

private:
	sf::Vector2f bulletOffset;
	float cd = .25f;
	float dmg = 25;
	sf::Vector2f scale;
	sf::Vector2f weaponOffset;
};


class AR :public weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin) override;
	sf::RectangleShape shape;

private:
	sf::Vector2f bulletOffset;
	float cd = .3f;
	float dmg = 34;
	sf::Vector2f scale;
	sf::Vector2f weaponOffset;
};


class Minigun :public weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin) override;
	sf::RectangleShape shape;

private:
	sf::Vector2f bulletOffset;
	float cd = .02f;
	float dmg = 10;
	sf::Vector2f scale;
	sf::Vector2f weaponOffset;
};