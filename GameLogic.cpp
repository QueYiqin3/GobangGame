#include "GameLogic.h"

GameLogic::GameLogic()
{
	reset();
}

//重置
void GameLogic::reset()
{
	for (int i = 0; i < 20; i++)
	{
		for (int j = 0; j < 20; j++)
		{
			board[i][j] = 0;
		}
	}
	curPlayer = 1;
}

//放置棋子
int GameLogic::place(int i,int j)
{
	if (i < 0 || i >= 20 || j < 0 || j >= 20)
	{
		return 0;
	}
	if (board[i][j] != 0)
	{
		return 0;
	}
	
			board[i][j] = curPlayer;

		//切换玩家
		if (curPlayer == 1)
		{
			curPlayer = 2;
		}
		else
		{
			curPlayer = 1;
		}

		return 1;
}

//返回数据
int GameLogic::getBoard(int i, int j)
{
	if (i < 0 || i >= 20 || j < 0 || j >= 20)
	{
		return 0;
	}
	return board[i][j];
}

//判断某方向同色数
int GameLogic::countDirection(int i, int j, int di, int dj)
{
	if (i < 0 || i >= 20 || j < 0 || j >= 20)
	{
		return 0;
	}

	int player = board[i][j];	
	if (player == 0) return 0;
	int count = 0;
	int row = i + di;
	int col = j + dj;

	while (row>=0&&row<20&&col>=0&&col<20&&player==board[row][col])
	{
		count++;
		row += di;
		col += dj;
	}
	return count;
}

//判断胜负
int GameLogic::checkWin(int i, int j)
{
	if (i < 0 || i >= 20 || j < 0 || j >= 20)
	{
		return 0;
	}

	int player = board[i][j];
	if (player == 0) return 0;

	int count = 0;
	int directions[4][2] = { {0,1},{1,0},{1,1},{1,-1} };
	//四个方向
	for (int d = 0; d < 4; d++)
	{
		int di = directions[d][0];
		int dj = directions[d][1];
		count += countDirection(i, j, di, dj) + countDirection(i, j, -di, -dj) + 1;
		if (count >= 5)
			return player;
	}
	return 0;
}