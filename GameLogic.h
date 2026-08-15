#pragma once
class GameLogic
{
public:
	GameLogic();
	~GameLogic();

	//重置
	void reset();

	//放置棋子
	int place(int i,int j);

	//数据储存
	int getBoard(int i,int j);//0为空，1为黑，2为白

	//判断胜负
	int checkWin(int i,int j);

private:
	int board[20][20];
	int curPlayer;//1为黑，2为白

	//判断某方向同色数量
	int countDirection(int i, int j,int di,int dj);

};
