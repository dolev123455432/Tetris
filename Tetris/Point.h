#pragma once
class Point
{
	int x;
	int y;
public:
	Point() : x(0), y(0) {}
	Point(int x, int y) : x(x), y(y) {}
	int getX();
	int getY();
	void setX(int x);
	void setY(int y);
};