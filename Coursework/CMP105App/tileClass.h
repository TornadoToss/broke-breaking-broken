#pragma once
#include "Framework/GameObject.h"

class tileClass : public sf::RectangleShape
{
public:
	tileClass();
	~tileClass();
	void setSemiSolid(bool);
	bool getSemiSolid();
	bool isCollider() { return collider; };
	void setCollider(bool b) { collider = b; };
	sf::FloatRect getCollisionBox();
	void setCollisionBox(float x, float y, float width, float height) { collisionBox = sf::FloatRect(x, y, width, height); };
	void setCollisionBox(sf::FloatRect fr) { collisionBox = fr; };
private:
	bool semiSolid = false;
	sf::FloatRect collisionBox;
	bool collider;
};