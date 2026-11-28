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
        }
        //В случае, если не обнаружен файл, делает initList и всё нормально

        fseek(file, 0, SEEK_END);
        long file_size = ftell(file);
        fseek(file, 0, SEEK_SET);
        int Item_count = file_size / sizeof(Item);
        //вычисление кол-ва элементов в файле.

        list->items = (Item*)malloc(Item_count * sizeof(Item));
        if (!list->items){
                fclose(file);
                fprintf(stderr, "Mem creation on opening file, check for any RAM errors\n");
                return -1;
        } //ошибка на выделение оперативки для листа

        size_t read_mem = fread(list->items, sizeof(Item), Item_count, file); //size_t - unsigned целочисленый тип данных, для корректного подсчёта байтов и последующих операций для подсчёта элементов л>
        fclose(flie);
        list->count = ;
        list->mem = new_mem

}
