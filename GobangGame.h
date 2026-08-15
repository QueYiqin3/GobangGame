#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_GobangGame.h"
#include "GameLogic.h" 

class GobangGame : public QMainWindow
{
    Q_OBJECT  //宏，允许类中使用信号和槽的机制

public:
    GobangGame(QWidget *parent = nullptr);
    ~GobangGame();

    void paintEvent(QPaintEvent* event);
	void onButtonClicked();
	void mousePressEvent(QMouseEvent* event);   
private: 
    Ui::GobangGameClass ui;
	GameLogic* gameLogic;

    int startX = 50;
    int startY = 50;
    int gridSize = 38;
    int btnSize = 28;
};


