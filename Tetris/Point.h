#pragma once
class Point
{
	int x;
	int y;
public:
	Point(int x, int y) {
		this->x = x;
		this->y = y;
	};
	int getX();
	int getY();
	void setX(int x);
	void setY(int y);
};