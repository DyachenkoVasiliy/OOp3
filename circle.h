#ifndef CIRCLE_H
#define CIRCLE_H

#include <QPainter>
#include <QPointF>

class Circle
{
private:
    double x;
    double y;
    double r;
    bool selected;

public:


    Circle(double x , double y , double r = 30.0, bool selected = false);


    void draw(QPainter *p) const;


    bool top(const QPointF &pt) const;


    void setSelected(bool s);
    bool isSelected() const;
};

#endif // CIRCLE_H
