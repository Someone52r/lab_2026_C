#include "bar.h"

//инициализируем лист как пустой, чтобы не сорить
void initList(ItemList* list){
        if (list == NULL){
                return;
        }
        list->first = NULL;
        list->last = NULL;
        list->count = 0;
}

//очистка памяти
void freeList(ItemList* list){
        if (list->next){
                free(list->next);
                list->next = NULL;
        }
        list->count = 0;

}

//грузим из файла
int LoadFromFile(ItemList* list, const char* filename) {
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

        list->next = (Item*)malloc(Item_count * sizeof(Item));
        if (!list->next){
                fclose(file);
                fprintf(stderr, "Mem creation on opening file, check for any RAM errors\n");
                return -1;
        } //ошибка на выделение оперативки для листа

        size_t read_mem = fread(list->next, sizeof(Item), Item_count, file); //size_t - unsigned целочисленый тип данных, для корректного подсчёта байтов и последующих операций для подсчёта элементов л>
        fclose(file);
        list->count = ;

}
