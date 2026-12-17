#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QVector>

class MainWindow : public QMainWindow //Описание что есть у окна
{
    Q_OBJECT //Нужно для создания мета объекта

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots: //функции, вызываемые по клику или нажатию
    void onDigitClicked();
    void onOperatorClicked();
    void onEqualsClicked();
    void onClearClicked();
    void onDotClicked();

private:
    QLineEdit *display;
        QPushButton *createButton(const QString &text, const char *member);
        bool evaluateExpression(const QString &expr, double &result);

        bool justEvaluated = false;
};

#endif // MAINWINDOW_H