#include "mainwindow.h"
#include <QApplication>
#include <QSplashScreen>
#include <QPixmap>
#include <QThread>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QPixmap pixmap(":/feel/opps.jpg");

    QSplashScreen splash(pixmap);
    splash.show();

    QFont font = splash.font();
    font.setPointSize(14);
    font.setBold(true);
    splash.setFont(font);

    splash.showMessage("При запуске приложения вы соглашаетесь на передачу своей души дьяволу ( ͡° ͜ʖ ͡°)",
                       Qt::AlignBottom | Qt::AlignHCenter,
                       Qt::black);
    a.processEvents();
    QThread::sleep(3);

    MainWindow w;
    w.show();

    splash.finish(&w);

    return a.exec();
}
