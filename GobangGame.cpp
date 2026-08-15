#include "GobangGame.h"
#include<QPainter>
#include<QPushButton>
#include<QMessageBox>

GobangGame::GobangGame(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
	gameLogic = new GameLogic();    

    //设置窗口
    setFixedSize(822, 822);
	setWindowTitle("GobangGame");

	//创建按钮
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            QPushButton* btn = new QPushButton;
            btn->setParent(this);

            //设置按钮位置
            int x = startX + i * gridSize - btnSize / 2;
            int y = startY + j * gridSize - btnSize / 2;
			btn->setGeometry(x, y, btnSize, btnSize);  

            //保存按钮位置信息
			btn->setProperty("row", i);
			btn->setProperty("col", j); 

			//设置按钮样式    
            btn->setStyleSheet(
                "QPushButton {"
                "   border: none;"
                "   background: transparent;"
                "}"
                "QPushButton:hover {"
                "   background: rgba(0, 0, 0, 0.08);"  // 悬停时微微变暗，提示可点击
                "   border-radius: 14px;"
                "}"
            );

				//连接按钮点击信号到槽函数  
                connect(btn, &QPushButton::clicked, this, &GobangGame::onButtonClicked);
        }
    }
   

}


GobangGame::~GobangGame()
{}

void GobangGame::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    //绘制棋盘
    
	QPen pen(Qt::black);
    for (int i = 0; i < 20; i++)
    {
        painter.drawLine(startX, startY + i * gridSize, startX + 19 * gridSize, startY + i * gridSize);
        painter.drawLine(startX + i * gridSize, startY, startX + i * gridSize, startY + 19 * gridSize);
	}

	//绘制棋子
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            int player = gameLogic->getBoard(i, j);
            if (player == 0)
                continue;
            int x = startX + i * gridSize;
            int y = startY + j * gridSize;
            int r = gridSize / 2 - 2;
            if (player == 1)
            {
                painter.setBrush(Qt::black);
                painter.setPen(Qt::black);
            }
            if (player == 2)
            {
                painter.setBrush(Qt::white);
                painter.setPen(Qt::gray);
            }
            painter.drawEllipse(QPoint(x, y), r, r);
        }
}
}

//悬停触发
void GobangGame::mousePressEvent(QMouseEvent* event)
{

}

//点击触发
void GobangGame::onButtonClicked()
{
    QPushButton* btn = qobject_cast <QPushButton*>(sender());
    if (!btn)
        return;

    int row = btn->property("row").toInt();
    int col = btn->property("col").toInt();
    //落子失败
    if (!gameLogic->place(row, col))
    {
        return;
    }

    update();

    //判断胜负 
    int winner = gameLogic->checkWin(row, col);
    if (winner == 1)
    {
        QMessageBox::information(this, "GAME_OVER", "BLACK_WINS！");
        gameLogic->reset();
        update();
    }
    else if (winner == 2)
    {
        QMessageBox::information(this, "GAME_OVER", "WHITE_WINS！");
        gameLogic->reset();
        update();
    }
}
