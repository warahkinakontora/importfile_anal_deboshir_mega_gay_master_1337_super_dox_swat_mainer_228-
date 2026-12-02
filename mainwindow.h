#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStringList>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btopen_clicked();
    void on_btfail_clicked();

private:
    Ui::MainWindow *ui;
    QStringList fileList;
    QString targetDir;
};

#endif // MAINWINDOW_H
