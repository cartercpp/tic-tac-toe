#include <iostream>
#include <set>
#include <algorithm>
#define NOMINMAX
#include <Windows.h>
#include <conio.h>

enum class CELL{NONE, A, B};

int main()
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

	auto setFlicker = [&h](bool visible) {
		CONSOLE_CURSOR_INFO info;
		GetConsoleCursorInfo(h, &info);
		info.bVisible = visible;
		SetConsoleCursorInfo(h, &info);
	};

	CELL board[3][3];
	for (int i = 0; i < 9; ++i)
		board[i / 3][i % 3] = CELL::NONE;

	bool playerA = true;
	int turns = 0;
	while (turns < 9)
	{
		int insertRow = 0,
			insertColumn = 0;

		setFlicker(true);
		bool piecePlaced = false;
		while (!piecePlaced)
		{
			SetConsoleCursorPosition(h, COORD{ .X = static_cast<SHORT>(insertColumn),
											   .Y = static_cast<SHORT>(insertRow) });

			switch (_getch())
			{
			case 'w':
				insertRow = std::max(insertRow - 1, 0);
				break;
			case 'a':
				insertColumn = std::max(insertColumn - 1, 0);
				break;
			case 's':
				insertRow = std::min(insertRow + 1, 2);
				break;
			case 'd':
				insertColumn = std::min(insertColumn + 1, 2);
				break;
			case 'e':
				if (board[insertRow][insertColumn] == CELL::NONE)
				{
					board[insertRow][insertColumn] = playerA ? CELL::A : CELL::B;
					playerA = !playerA;
					piecePlaced = true;
				}
				break;
			}
		}

		setFlicker(false);
		for (int row = 0; row < 3; ++row)
		{
			SetConsoleCursorPosition(h, COORD{ .X = 0, .Y = static_cast<SHORT>(row) });
			for (int column = 0; column < 3; ++column)
			{
				switch (board[row][column])
				{
				case CELL::NONE:
					std::cout << ' ';
					break;
				case CELL::A:
					std::cout << 'O';
					break;
				case CELL::B:
					std::cout << 'X';
					break;
				}
			}
		}

		auto isSolved = [](const std::set<CELL>& s) {
			return (s.size() == 1) && (*s.begin() != CELL::NONE);
		};

		bool gameFinished = false;
		for (int i = 0; i < 3; ++i)
		{
			const std::set<CELL> temp{ board[i][0], board[i][1], board[i][2] },
								 temp2{ board[0][i], board[1][i], board[2][i] };

			if (isSolved(temp) || isSolved(temp2))
			{
				gameFinished = true;
				break;
			}
		}

		const std::set<CELL> temp{ board[0][0], board[1][1], board[2][2] },
							 temp2{ board[0][2], board[1][1], board[2][0] };

		if (isSolved(temp) || isSolved(temp2))
			gameFinished = true;

		if (gameFinished)
			break;

		++turns;
	}
}