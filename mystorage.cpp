#include "mystorage.h"

MyStorage::MyStorage(int v)
{
    volum = v;
    count = 0;
    arr = new Circle*[volum];

    for (int i = 0; i < volum; ++i)
        this->arr[i] = nullptr;
}

MyStorage::~MyStorage(){

    for (int i = 0; i < count; ++i)
        delete arr[i];

    delete[] arr;
    arr = nullptr;
    count = 0;
    volum = 0;
};




int MyStorage::getCount() const
{
    return count;
}

void MyStorage::add(Circle* obj)
{
    if (obj != nullptr && count < volum)
    {
        arr[count] = obj;
        count++;
    }
}

void MyStorage::removeAt(int i)
{
    if (i >= 0 && i < count)
    {
        delete arr[i];

        for (int j = i; j < count - 1; ++j)
        {
            arr[j] = arr[j + 1];
        }

        arr[count - 1] = nullptr;
        count--;
    }
}


Circle* MyStorage::operator[](int i) const
{
    if (i >= 0 && i < count)
    {
        return arr[i];
    }
    else
    {
        return nullptr;
    }
}
