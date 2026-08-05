#ifndef MYSTORAGE_H
#define MYSTORAGE_H

#include "circle.h"

class MyStorage
{
private: //bbe
    Circle** arr;
    int volum;
    int count;
public:
    MyStorage(int v);
    ~MyStorage();

    void add(Circle* obj);
    void removeAt(int i);
    int  getCount() const;

    Circle* operator[](int i) const;
};

#endif // MYSTORAGE_H
