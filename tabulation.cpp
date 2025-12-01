#include "tabulation.h"
#include <QCoreApplication>
#include <QtMath> // Подключаем для qSqrt, qTan, qCos, qSin

tabulation::tabulation(QObject *parent)
    : QObject{parent}
{
}

void tabulation::button1_Clicked(QString str)
{
    auto strList = str.split(" ");
    double start = strList.at(0).toDouble();
    double step = strList.at(1).toDouble();
    double fin = strList.at(2).toDouble();
    auto it = start;

    strCalc = "";
    while (it <= fin)
    {
        // Проверяем, чтобы tan(x) и cot(x) были определены и результат под корнем >= 0
        // tan(x) = sin(x) / cos(x), cot(x) = cos(x) / sin(x)
        // => cot(x) * tan(x) = 1, если sin(x) != 0 и cos(x) != 0
        // Но при этом могут быть случаи, где tan или cot не определены (x = Pi/2 + n*Pi и т.д.)
        // Проверим на близость к асимптотам

        bool isValid = true;
        double tanX = 0, cotX = 0;

        // Проверка на tan(x)
        if (qFuzzyIsNull(qCos(it))) {
            isValid = false;
        } else {
            tanX = qTan(it);
        }

        // Проверка на cot(x) = 1 / tan(x)
        if (qFuzzyIsNull(tanX)) {
            isValid = false;
        } else {
            cotX = 1.0 / tanX;
        }

        if (isValid) {
            double y = qSqrt(cotX * tanX);
            strCalc += "x=" + QString::number(it, 'g', 10) +
                       " y=" + QString::number(y, 'g', 10) + "\n";
        } else {
            strCalc += "x=" + QString::number(it, 'g', 10) +
                       " y=undefined\n";
        }

        it += step;
    }
    emit tabDate(strCalc);
}

void tabulation::button3_Clicked()
{
    QCoreApplication::quit();
}
