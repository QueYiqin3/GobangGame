#include "GobangGame.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    //应用程序对象 
    QApplication app(argc, argv);
    //实例化窗口对象
    GobangGame window;
    window.show();
        //应用程序进入消息循环
    return app.exec();
}
