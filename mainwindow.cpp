#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileDialog>
#include <QDir>
#include <QImage>
#include <QMessageBox>
#include <QFileInfo>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->progressb->setValue(0);

    ui->spinw->setRange(10, 5000);
    ui->spinw->setValue(800);

    ui->spinh->setRange(10, 5000);
    ui->spinh->setValue(600);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btopen_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, "Выберите папку с картинками");
    if (dir.isEmpty()) return;

    QDir directory(dir);
    QStringList filters;
    filters << "*.jpg" << "*.jpeg" << "*.png" << "*.bmp";

    QFileInfoList files = directory.entryInfoList(filters, QDir::Files);

    fileList.clear();
    for (const QFileInfo &file : files) {
        fileList.append(file.absoluteFilePath());
    }

    targetDir = dir + "/optimized";
    QDir().mkpath(targetDir);

    ui->text->append("Найдено файлов: " + QString::number(fileList.size()));
    ui->progressb->setMaximum(fileList.size());
}

void MainWindow::on_btfail_clicked()
{
    if (fileList.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала выберите папку с картинками!");
        return;
    }

    ui->progressb->setValue(0);
    int width = ui->spinw->value();
    int height = ui->spinh->value();
    QString format = ui->combof->currentText();
    int successCount = 0;

    for (int i = 0; i < fileList.size(); ++i) {
        QString filePath = fileList[i];
        QImage image(filePath);

        if (image.isNull()) {
            ui->text->append("Ошибка: не удалось загрузить " + filePath);
            continue;
        }

        QImage scaled = image.scaled(width, height, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        QFileInfo fileInfo(filePath);
        QString newFileName = targetDir + "/" + fileInfo.baseName() + "." + format.toLower();

        if (scaled.save(newFileName, format.toStdString().c_str(), 90)) {
            successCount++;
            ui->text->append("Сохранено: " + newFileName);
        } else {
            ui->text->append("Ошибка сохранения: " + newFileName);
        }

        ui->progressb->setValue(i + 1); // progressB
        QCoreApplication::processEvents();
    }

    QMessageBox::information(this, "Готово", "Успешно обработано: " + QString::number(successCount) + " файлов.");
}
