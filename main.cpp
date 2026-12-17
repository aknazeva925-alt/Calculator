#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv); //точка входа

    //ТЕМА
    a.setStyleSheet(R"(
            QMainWindow {
                background-color: #191970;
            }
            QLineEdit {
                background-color: #B0E0E6;
                color: #000080;
                border: 2px solid #00BFFF;
                border-radius: 10px;
                font-size: 22px;
                padding: 8px;
            }
            QPushButton {
                background-color: #6495ED;
                color: #000080;
                border: 2px solid #B0E0E6;
                border-radius: 8px;
                font-size: 18px;
                font-weight: bold;
                padding: 6px;
            }
            QPushButton:hover {
                background-color: #87CEFA;
            }
            QPushButton:pressed {
                background-color: #00BFFF;
            }
        )");



    MainWindow w;
    w.show();
    return a.exec();
}