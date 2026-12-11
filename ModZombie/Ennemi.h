#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <SFML/Audio.hpp>
enum class EnemiType
{
    Zombie,
    Tank,
    Fast,
    Small,
    Boss,
    Muk,
};
struct Trail
{
    sf::Vector2f position;
    float life;
};


class Ennemi 
{
public:
    std::vector<Trail> trail;
    Ennemi(sf::Vector2f position, EnemiType type = EnemiType::Zombie);
    ~Ennemi();
    void update(float dt,const sf::Vector2f& positionJoueur);
    void draw(sf::RenderWindow& window);
    sf::Vector2f getPosition() const ;
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
    void takeDamage(float dmg);
    float hp = 100;
    bool isDead() const { return hp <= 0; }
    int scoreReward = 20;
    sf::CircleShape shape;
    float getRadius() {return shape.getRadius();}
    void move(sf::Vector2f offset) {shape.move(offset); }
    EnemiType _type;
    static void spawnEnnemi(sf::Vector2f position, EnemiType type = EnemiType::Zombie);
    bool isBoss = false;
    float maxHp = 15000;
    bool isMuk = false;
    float teleportTimer = 0.f;
    
    std::string name = "Zob le Zombie";
private:
    sf::SoundBuffer buffer;
    std::vector<sf::Sound> sounds;
    float speed = 80.f;    
};

