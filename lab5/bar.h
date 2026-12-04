#ifndef BAR_H
#define BAR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Item {
        int id;
        char name [30];
        int amount;
        char description [250];
        float price;
        //для двусвязного списка:
        struct Item* next;
        struct Item* prev;
} Item;
typedef struct ItemList {
        Item* first;
        Item* last;
        int count;
} ItemList;

void initList(ItemList* list); //инициализация
void freeList(ItemList* list); //очиска памяти
int addItem(ItemList* list, const Item sourse); //добавление элемента в самый конец
int LoadFromFile(ItemList* list, const char* filename); //загрузка с файла
void get_item();


#endif