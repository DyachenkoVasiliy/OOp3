#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QString>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    ,storage(100)
{

    ui->setupUi(this);

}


MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::paintEvent(QPaintEvent *event)
{
    QPainter p(this);
    for (int i = 0; i < storage.getCount(); ++i)
    {
        Circle *c = storage[i];
        if (c != nullptr)
        {
            c->draw(&p);
        }
    }
    //MainWindow::paintEvent(event);
}


void MainWindow::mousePressEvent(QMouseEvent *e)
{
    if (e->button() != Qt::LeftButton)
    {
        QMainWindow::mousePressEvent(e);
        return;
    }

    const QPointF p = e->position();
    int topIndex = -1;
    for (int i = storage.getCount() - 1; i >= 0; --i)
    {
        Circle *c = storage[i];
        if (c != nullptr && c->top(p))
        {
            topIndex = i;
            break;
        }
    }

    if (topIndex == -1)
    {
        clearSelection();
        Circle *circule = new Circle(p.x(), p.y());
        storage.add(circule);
       update();
        //repaint();
        return;
    }
    const bool ctrl = (e->modifiers() & Qt::ControlModifier);
    Circle *target = storage[topIndex];

    if (ctrl)
    {
        target->setSelected(!target->isSelected());
    }
    else
    {
        if (target->isSelected())
        {

             clearSelection();
        }
        else
        {
        clearSelection();
        target->setSelected(true);
        }
    }
    //repaint();
   update();
    //MainWindow::mousePressEvent(e);
}

void MainWindow::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Delete)
    {
        for (int i = storage.getCount() - 1; i >= 0; --i)
        {
            Circle *c = storage[i];
            if (c != nullptr && c->isSelected())
                storage.removeAt(i);
        }
        update();
        return;
    }

    //QMainWindow::keyPressEvent(e);
}

void MainWindow::clearSelection()
{
    for (int i = 0; i < storage.getCount(); ++i)
    {
        Circle *c = storage[i];
        if (c != nullptr && c->isSelected())
            c->setSelected(false);
    }
}


void MainWindow::resizeEvent(QResizeEvent *event){
    QSize size  = event->size();
    QString str=QString("%1 x %2").arg(size.width()).arg(size.height());
    ui->statusbar->showMessage(str);
}
