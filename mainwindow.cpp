#include "mainwindow.h"
#include <QVBoxLayout>
#include <QMessageBox>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Калькулятор");
    resize(300, 400);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    //interface
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    display = new QLineEdit("0");
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setStyleSheet("font-size: 22px; padding: 8px;");
    mainLayout->addWidget(display);

    QGridLayout *grid = new QGridLayout();
    mainLayout->addLayout(grid);

    grid->addWidget(createButton("7", SLOT(onDigitClicked())), 0, 0);
    grid->addWidget(createButton("8", SLOT(onDigitClicked())), 0, 1);
    grid->addWidget(createButton("9", SLOT(onDigitClicked())), 0, 2);
    grid->addWidget(createButton("/", SLOT(onOperatorClicked())), 0, 3);

    grid->addWidget(createButton("4", SLOT(onDigitClicked())), 1, 0);
    grid->addWidget(createButton("5", SLOT(onDigitClicked())), 1, 1);
    grid->addWidget(createButton("6", SLOT(onDigitClicked())), 1, 2);
    grid->addWidget(createButton("*", SLOT(onOperatorClicked())), 1, 3);

    grid->addWidget(createButton("1", SLOT(onDigitClicked())), 2, 0);
    grid->addWidget(createButton("2", SLOT(onDigitClicked())), 2, 1);
    grid->addWidget(createButton("3", SLOT(onDigitClicked())), 2, 2);
    grid->addWidget(createButton("-", SLOT(onOperatorClicked())), 2, 3);

    grid->addWidget(createButton("0", SLOT(onDigitClicked())), 3, 0);
    grid->addWidget(createButton(".", SLOT(onDotClicked())), 3, 1);
    grid->addWidget(createButton("=", SLOT(onEqualsClicked())), 3, 2);
    grid->addWidget(createButton("+", SLOT(onOperatorClicked())), 3, 3);

    grid->addWidget(createButton("C", SLOT(onClearClicked())), 4, 0, 1, 4);
}

MainWindow::~MainWindow() {}

QPushButton *MainWindow::createButton(const QString &text, const char *member)
{
    //Создание кнопки, размера и настройка обозначений в ней
    QPushButton *btn = new QPushButton(text);
    btn->setMinimumSize(60, 60);
    btn->setStyleSheet("font-size: 18px;");
    connect(btn, SIGNAL(clicked()), this, member);
    return btn;
}

void MainWindow::onDigitClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
        if (!btn) return;

        if (justEvaluated) {
            display->setText("0");
            justEvaluated = false;
        }

        if (display->text() == "0")
            display->setText(btn->text());
        else
            display->setText(display->text() + btn->text());
}

void MainWindow::onOperatorClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    justEvaluated = false;

       QString text = display->text();
       if (!text.isEmpty()) {
           QChar last = text.back();
           if (last == '+' || last == '-' || last == '*' || last == '/') {
               text.chop(1);
               display->setText(text);
           }
       }

       display->setText(display->text() + btn->text());
}

void MainWindow::onDotClicked()
{
    justEvaluated = false;

    QString text = display->text();

    // Если после результата начинаем с нуля
    if (justEvaluated) {
        display->setText("0.");
        justEvaluated = false;
        return;
    }

    // Берём только текущее число (после последнего оператора)
    int pos = -1;
    for (int i = text.length() - 1; i >= 0; --i) {
        QChar c = text[i];
        if (c == '+' || c == '-' || c == '*' || c == '/') {
            pos = i;
            break;
        }
    }
    QString currentNumber = text.mid(pos + 1);

    // Если в текущем числе уже есть точка или оно пустое — ничего не делаем
    if (currentNumber.contains('.') || currentNumber.isEmpty())
        return;

    display->setText(text + ".");
}

void MainWindow::onEqualsClicked()
{
    QString expr = display->text();
        double result = 0;

        if (!evaluateExpression(expr, result)) {
            QMessageBox::warning(this, "Ошибка", "Некорректное выражение или деление на ноль");
            return;
        }

        display->setText(QString::number(result));
        justEvaluated = true;
}

void MainWindow::onClearClicked()
{
    display->setText("0");
       justEvaluated = false;
}

bool MainWindow::evaluateExpression(const QString &expr, double &result)
{
    if (expr.isEmpty()) return false;

    QVector<double> numbers;
    QVector<QChar> operators;

    QString numStr;
    for (int i = 0; i < expr.length(); ++i) {
        QChar c = expr[i];
        if (c.isDigit() || c == '.') {
            numStr += c;
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (numStr.isEmpty()) return false;
            numbers.append(numStr.toDouble());
            numStr.clear();
            operators.append(c);
        } else {
            return false;
        }
    }
    if (numStr.isEmpty()) return false;
    numbers.append(numStr.toDouble());

    if (numbers.size() != operators.size() + 1) return false;

    //умножение и деление
    for (int i = 0; i < operators.size(); ) {
        if (operators[i] == '*' || operators[i] == '/') {
            double left = numbers[i];
            double right = numbers[i + 1];
            double res = 0;

            if (operators[i] == '*') {
                res = left * right;
            } else {
                if (right == 0) return false;
                res = left / right;
            }

            numbers[i] = res;
            numbers.remove(i + 1);
            operators.remove(i);
        } else {
            ++i;
        }
    }

    //сложение и вычитание
    result = numbers[0];
    for (int i = 0; i < operators.size(); ++i) {
        if (operators[i] == '+')
            result += numbers[i + 1];
        else if (operators[i] == '-')
            result -= numbers[i + 1];
        else
            return false;
    }

    return true;
}