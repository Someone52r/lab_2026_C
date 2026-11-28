#include "bar.h"

//инициализируем лист как пустой, чтобы не сорить
void initList(ItemList* list){
        list->first = NULL;
        list->last = NULL;
        list->count = 0;
        list->mem = 0;
}

//очистка памяти
void freeList(ItemList* list){
        if (list->items){
                free(list->items);
                list->items = NULL;
        }
        list->count = 0;
        list->mem = 0;
}

//увеличение листа
void ListUp (ItemList* list){
        if (list->count >= list->mem){
        //в случае, если предметов больше чем выделенной на них "ячеек" памяти
                int new_mem = (list->mem == 0) ? 2 : list->mem + 1;
                Item* new_Item = (Item*)malloc(new_mem * sizeof(Item));
                //буферная new_Item
                if (!new_Item){ 
                        fprintf(stderr, "Mem creation error, check for any abnormalities (low disk mem, read only folder & etc.)\n");
                        exit(1);
                        //жёстко завершает программу, выкидывает в терминал, туда же выплёвывает текст об ошибке 
                }

                list->items = new_Item
                list->mem = new_mem
                //после проверки записываем расширенный в 2 раза массив 
        }
}


//грузим из файла
int loadFromFile(ItemList* list, const char* filename) {
        FILE* file = fopen(filename, "r");
        if (!file) {
                initList(list);
                return 0;
