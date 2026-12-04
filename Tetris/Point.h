#pragma once
#include <iostream>
#include <stdio.h>

class Point
{
	int x;
	int y;
public:
	Point() : x(0), y(0) {}
	Point(int x, int y) : x(x), y(y) {}
	Point(const Point& p) : x(p.x), y(p.y) {}
	int getX() const;
	int getY() const;
	void setX(int x);
	void setY(int y);
};