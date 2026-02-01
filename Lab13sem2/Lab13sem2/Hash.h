#pragma once
#include <iostream>
#include <string>

#define HASHDEL (void*) -1

struct Object
{
    void** data;
    int size;
    int N;
    int(*getKey)(void*);
    double loadFactor;
    int collisionCount;

    Object(int, int(*)(void*));
    ~Object();

    bool insert(void*);
    bool insertWithReplace(void*);
    int searchInd(int key);
    void* search(int key);
    void* deleteByKey(int key);
    bool deleteByValue(void*);
    void scan(void(*f)(void*));

    // Новые методы
    void resize();
    bool needsResize();
    bool keyExists(int key);
    void printStatistics();
    int findFreeSlot(); 
    void* replaceElement(int key, void* newElement); 
private:
    void rehash(int newSize);
};

static void* DEL = (void*)HASHDEL;
Object create(int size, int(*getkey)(void*));


bool isValidInteger(const std::string& str);
int getValidInteger(const std::string& prompt);
std::string getValidString(const std::string& prompt);
char getValidChoice(const std::string& prompt); 

#undef HASHDEL