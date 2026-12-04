#pragma once
#include <SFML/Graphics.hpp>
#include <utility>
#include <iostream>

class Weapon
{
public:
	Weapon(sf::Vector2f size, sf::Vector2f WeaponOffset, float cd, float dmg,
		sf::Color color, sf::Vector2f parentOrigin)
		: WeaponOffset(WeaponOffset), cd(cd), dmg(dmg)
	{
		shape.setSize(size);
		shape.setFillColor(color);
		shape.setOrigin({ -WeaponOffset.x, -WeaponOffset.y });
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
	sf::Vector2f WeaponOffset;
};



class Pistolet :public Weapon 
{
public:
	 void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	 sf::RectangleShape shape;

	 Pistolet(sf::Color color, sf::Vector2f parentOrigin)
		 : Weapon({ 10.f, 4.f }, 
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
	sf::Vector2f bulletOffset = sf::Vector2f({20.f, 12.f});
	float cd = 1.5f;
	float dmg = 40;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset = sf::Vector2f({10,0});
};



class Shotgun :public Weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;
	Shotgun(sf::Color color, sf::Vector2f parentOrigin)
		: Weapon({ 15.f, 8.f },
			{ 0.f, 10.f },
			2.f,
			30.f,
			color,
			parentOrigin)
	{

	};

	void decrementCd(float dt) {
		_cd -= dt;
		std::cout << _cd;
	};
private:
	sf::Vector2f bulletOffset = sf::Vector2f({15.f, 14.f});
	float cd = 2;
	float dmg = 30;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};



class MP5 :public Weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;
	MP5(sf::Color color, sf::Vector2f parentOrigin)
		: Weapon({ 15.f, 2.f },
			{ 0.f, 10.f },
			.25f,
			25.f,
			color,
			parentOrigin)
	{

	};virtual void decrementCd(float dt) {
		_cd -= dt;
		std::cout << _cd;
	};
private:
	sf::Vector2f bulletOffset = sf::Vector2f({15.f, 11.f});
	float cd = .25f;
	float dmg = 25;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};


class AR :public Weapon 
{
public:
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;
	AR(sf::Color color, sf::Vector2f parentOrigin)
		: Weapon({ 25.f, 4.f },
			{ 0.f, 10.f },
			.3f,
			34.f,
			color,
			parentOrigin)
	{

	};virtual void decrementCd(float dt) {
		_cd -= dt;
		std::cout << _cd;
	};
private:
	sf::Vector2f bulletOffset = sf::Vector2f({ 25.f, 2.f });
	float cd = .3f;
	float dmg = 34;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};


class Minigun :public Weapon 
{
public:
	Minigun(sf::Color color, sf::Vector2f parentOrigin)
	: Weapon({ 60.f, 10.f },
		{ -5.f, 10.f },
		.3f,
		34.f,
		color,
		parentOrigin)
{

};virtual void decrementCd(float dt) {
	_cd -= dt;
	std::cout << _cd;
};
	void shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt) override;
	sf::RectangleShape shape;
	float _cd = 0.f;

private:
	sf::Vector2f bulletOffset = sf::Vector2f({ 55.f, 15.f });
	float cd = .02f;
	float dmg = 10;
	sf::Vector2f scale;
	sf::Vector2f WeaponOffset;
};