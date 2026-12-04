#include <iostream>
#include <Windows.h>
#include "Point.h"

int Point::getX() const
{
	return x;
}

int  Point::getY() const
{
	return y;
}

void Point::setX(int x)
{
	this->x = x;
}

void Point::setY(int y)
{
	this->y = y;
}



