#pragma once
#include <SFML/Graphics.hpp>
#include <utility>
#include <iostream>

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

	}
	virtual void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) = 0;
	sf::RectangleShape shape;

	virtual void decrementCd(float dt) {
			_cd -= dt;
		std::cout << _cd;
	};
	float _cd = 0.f;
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
	 void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	 sf::RectangleShape shape;

	 Pistolet(sf::Color color, sf::Vector2f parentOrigin)
		 : weapon({ 20.f, 4.f }, 
				  { 0.f, 10.f }, 
			      1.5f,
			      40.f,
			      color, 
			      parentOrigin) 
	 {

	 };

	 float _cd = 0.f;

	 void decrementCd(float dt) override {
		 _cd -= dt;
		 std::cout << _cd;
	 };
private:
	sf::Vector2f bulletOffset = sf::Vector2f({20.f, 14.f});
	float cd = 1.5f;
	float dmg = 40;
	sf::Vector2f scale;
	sf::Vector2f weaponOffset = sf::Vector2f({10,0});
};



class Shotgun :public weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;

	void decrementCd(float dt) {
		_cd -= dt;
		std::cout << _cd;
	};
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
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;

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
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;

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
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;

private:
	sf::Vector2f bulletOffset;
	float cd = .02f;
	float dmg = 10;
	sf::Vector2f scale;
	sf::Vector2f weaponOffset;
};