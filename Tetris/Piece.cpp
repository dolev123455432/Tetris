#include <iostream>
#include "Piece.h"

void Piece::createI()
{
	Point origin = position[0];
	position[1] = Point(origin.getX() + 1, origin.getY());
	position[2] = Point(origin.getX() + 2, origin.getY());
	position[3] = Point(origin.getX() + 3, origin.getY());
}

void Piece::createJ()
{
	Point origin = position[0];
	position[1] = Point(origin.getX() + 1, origin.getY());
	position[2] = Point(origin.getX() + 1, origin.getY() - 1);
	position[3] = Point(origin.getX() + 1, origin.getY() - 2);
}

void Piece::createL()
{
	Point origin = position[0];
	position[1] = Point(origin.getX(), origin.getY() + 1);
	position[2] = Point(origin.getX(), origin.getY() + 2);
	position[3] = Point(origin.getX() + 1, origin.getY() + 2);
}

void Piece::createO()
{
	Point origin = position[0];
	position[1] = Point(origin.getX() + 1, origin.getY());
	position[2] = Point(origin.getX(), origin.getY() + 1);
	position[3] = Point(origin.getX() + 1, origin.getY() + 1);
}

void Piece::createS()
{
	Point origin = position[0];
	position[1] = Point(origin.getX() + 1, origin.getY());
	position[2] = Point(origin.getX() + 1, origin.getY() - 1);
	position[3] = Point(origin.getX() + 2, origin.getY() - 1);
}

void Piece::createT()
{
	Point origin = position[0];
	position[1] = Point(origin.getX() + 1, origin.getY());
	position[2] = Point(origin.getX() + 1, origin.getY() + 1);
	position[3] = Point(origin.getX() + 2, origin.getY());
}

void Piece::createZ()
{
	Point origin = position[0];
	position[1] = Point(origin.getX() + 1, origin.getY());
	position[2] = Point(origin.getX() + 1, origin.getY() + 1);
	position[3] = Point(origin.getX() + 2, origin.getY() + 1);
}

Point* Piece::GetPositions()
{
	return position;
}

void Piece::PrintShape()
{
	int minX = position[0].getX();
	int maxX = position[0].getX();
	int minY = position[0].getY();
	int maxY = position[0].getY();

	for (int i = 1; i < P_SIZE; ++i)
	{
		if (position[i].getX() < minX) minX = position[i].getX();
		if (position[i].getX() > maxX) maxX = position[i].getX();
		if (position[i].getY() < minY) minY = position[i].getY();
		if (position[i].getY() > maxY) maxY = position[i].getY();
	}

	for (int y = minY; y <= maxY; ++y)
	{
		for (int x = minX; x <= maxX; ++x)
		{
			bool occupied = false;
			for (int i = 0; i < P_SIZE; ++i)
			{
				if (position[i].getX() == x && position[i].getY() == y)
				{
					occupied = true;
					break;
				}
			}

			std::cout << (occupied ? "[]" : "  ");
		}
		std::cout << '\n';
	}
}

void Piece::MoveLeft()
{
	if (position[0].getX() > GetLeftBorder())
	{
		for (int i = 0; i < P_SIZE; ++i)
		{
			position[i] = Point(position[i].getX() - 1, position[i].getY());
		}
	}
}

void Piece::MoveRight()
{
	if (position[P_SIZE - 1].getX() < GetRightBorder())
	{
		for (int i = 0; i < P_SIZE; ++i)
		{
			position[i] = Point(position[i].getX() + 1, position[i].getY());
		}
	}
}