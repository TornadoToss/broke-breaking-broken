#pragma once
#include "Framework/GameObject.h"
#include "Framework/Collision.h"
#include "Framework/VectorHelper.h"
#include "Framework/Animation.h"
#include "Framework/AudioManager.h"
#include "tileClass.h"
#include "LevelMap.h"
#include "Difficulty.h"
#include <iostream>
#include <cstdlib>
class Player :
    public GameObject
{
public:
    Player();
    ~Player();
    void handleInput(float dt);
    void update(float dt, sf::RenderWindow* window);
    void collisionResponse(tileClass* tile, float dt);
    void collisionCheck(LevelMap lvlMap, float dt);
    void jumpFunc();
    int getMoneyHeld();
    void setMoneyHeld(int);
    bool getImmuneStatus();
    void beHurt(float dt, Difficulty* diff);
    void reset();
    void setAudioManager(AudioManager* audioManager);
    bool facingRight;

    //things upgrades need to access are public
    float maxJumps = 2.f;
    float maxSpeed = 200.f;
    float maxDownwardVelocity = 700.f;
    float jumpVelocity = -2.5f;
    float coinMagnetRange = 0.f;
    float nukesOwned = 0.f; //if this is ever 1, the game ends
protected:
    Animation walk;
    Animation jump;
    Animation fall;
    Animation hurt;
    Animation* currentAnimation;
private:
    AudioManager* audioMan;

    void animatePlayer(float dt);
    bool currentlyImmune;
    double timeSinceHit;
    float timeSinceJump;
    int moneyHeld;
    float scale;
    float speed;
    bool onFloor;
    int jumpsLeft;
   
    sf::Vector2f posBeforeUpdate;
    sf::Vector2f gravity;
    sf::Vector2f stepVelocity;
    sf::Texture playerTexture;
};

