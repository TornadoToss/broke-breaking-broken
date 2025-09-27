#include "tileClass.h"

tileClass::tileClass(){}
tileClass::~tileClass() {}

void tileClass::setSemiSolid(bool z) {
	semiSolid = z;
}

//get if the tile is semi solid
bool tileClass::getSemiSolid() {
	return semiSolid;
}

//return collision box - code pulled from gameObject framework
sf::FloatRect tileClass::getCollisionBox()
{
	return sf::FloatRect(collisionBox.left + getPosition().x - getOrigin().x, collisionBox.top + getPosition().y - getOrigin().y, collisionBox.width, collisionBox.height);
}
