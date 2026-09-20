
#include <QApplication>
#include "ui/gamewidget.h"
#include<QLabel>
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    GameWidget widget;
    widget.setWindowTitle("修仙升级");
   // widget.setWindowIcon(QIcon("D:\\桌面\\图片资源\\马头.png"));
    widget.resize(1024, 768);
    //widget.resize(2160,1440);
    //widget.setFixedSize(1024, 768);
    widget.show();


    return app.exec();
}
