#include <iostream>
#include "Piece.h"

int main()
{
	const pieceType types[] = { I, J, L, O, S, T, Z };
	const char* names[] = { "I", "J", "L", "O", "S", "T", "Z" };
	const int numberOfTypes = sizeof(types) / sizeof(types[0]);

	for (int typeIndex = 0; typeIndex < numberOfTypes; ++typeIndex)
	{
		Piece piece(types[typeIndex], Point(0, 0));
		Point* positions = piece.GetPositions();
		bool hasFourDistinctSquares = true;

		for (int i = 0; i < P_SIZE; ++i)
		{
			for (int j = i + 1; j < P_SIZE; ++j)
			{
				if (positions[i].getX() == positions[j].getX() &&
					positions[i].getY() == positions[j].getY())
				{
					hasFourDistinctSquares = false;
				}
			}
		}

		std::cout << names[typeIndex] << "-piece:\n";
		piece.PrintShape();

		if (!hasFourDistinctSquares)
		{
			std::cerr << names[typeIndex] << "-piece test failed: duplicate square positions.\n";
			return 1;
		}

		std::cout << names[typeIndex] << "-piece test passed.\n\n";
	}

	std::cout << "All piece tests passed.\n";
	return 0;
}
