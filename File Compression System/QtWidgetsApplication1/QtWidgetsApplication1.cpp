#include "QtWidgetsApplication1.h"
#include <QApplication>
#include <QPushButton>

QtWidgetsApplication1::QtWidgetsApplication1(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    QPushButton* button = new QPushButton("Click Me", this);
    button->setGeometry(100, 100, 200, 50);
}




QtWidgetsApplication1::~QtWidgetsApplication1()
{}

