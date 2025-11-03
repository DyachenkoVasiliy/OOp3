#include "circle.h"
#include <QtMath>

Circle::Circle(double x, double y, double r, bool selected)
{
    this->x = x;
    this->y = y;
    this->r = r;
    this->selected = selected;
}

void Circle::draw(QPainter *p) const
{
  //  QPen pen;


    QColor fillColor;
    QColor fillPen;
    if (this->isSelected())
    {
        fillColor = QColor(80, 200, 120);
        fillPen = QColor(80,200,100);
    }
    else
    {
        fillColor = QColor(170, 170, 170);
        fillPen = QColor(170,170,170);
    }
    p->setPen(fillPen);
    p->setBrush(fillColor);
    p->drawEllipse(QPointF(this->x, this->y), this->r, this->r);
}

bool Circle::top(const QPointF &pt) const
{
    double dx = pt.x() - this->x;
    double dy = pt.y() - this->y;
    if ((dx * dx + dy * dy) <= (this->r * this->r))

    {
        return true;
    }
    else
    {
        return false;
    }
}

void Circle::setSelected(bool s)
{
    this->selected = s;
}
bool Circle::isSelected() const
{
    return this->selected;
}
