#ifndef BAR_H
#define BAR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Item {
        int id;
        char name [30];
        int amount(l);
        char description [250];
        float price(dollars);
        struct Item* next;
        struct Item* prev;
} Item;
typedef struct ItemList {
        Item* first;//замени все итемс в своём коде, так чтобы там были соответственно next и prev из Айтема, а 
        Item* last;
        int count;
        int mem;
} ItemList;

/*
#1  ItemList->first->val

#n  *Item current = ItemList->first;
    current->vals;
проходим в форе пока (либо по индексу не дойдём, дибо не найдём нуж. знач. либо ещё какое-то услов.)
    current = current->next;

*/

void initList(ItemList* list); //инициализация
void freeList(ItemList* list); //очиска памяти
int ListUp(ItemList* list); //расширение занимаемой памяти листом на 1 (кол-во элементов и память +1)
int LoadFromFile(ItemList* list, const char* filename); //загрузка с файла
void get_item();
void ();



#endif
