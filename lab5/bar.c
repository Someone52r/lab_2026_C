#include "bar.h"

//инициализируем лист как пустой, чтобы не сорить
void initList(ItemList* list){
    if (!list) return; //!list ~ list == NULL
    list->first = NULL;
    list->last = NULL;
    list->count = 0;
}

//очистка памяти
void freeList(ItemList* list){
    if (!list) return;
    Item* now = list->first;
    //буферная переменная для очистки
    while (now) { // if(now) ~ if(now != NULL)
        Item* next = now->next;
        free(now);  
        now = next;
    } //очистка перебором с начала
    list->first = NULL;
    list->last = NULL;
    list->count = 0;
}

int addItem(ItemList* list, const Item* source) {
    if (!list || !source) return 0;
    Item* new_item = malloc(sizeof(Item));
    if (!new_item) return 0;
    //в случае, если пустые лист и входничок

    *new_item = *source;
    new_item->next = NULL;
    new_item->prev = list->last;

    if (list->last) {
        list->last->next = new_item;
    } else {
        list->first = new_item;
    }
    //переопределение следующего и предыдущего элементов
    list->last = new_item;
    list->count++;

    return 1;
}
int deleteItem (ItemList* list, int id) {
    if (!list) return 0;
    Item* now = list->first;
    while (now && now->id != id) now = now->next;
    if (!now) return 0;
    if (now->prev) now->prev->next = now->next;
    else list->first = now->next;
    
    if(now->next) now->next->prev = now->prev;
    else list->last = now->prev;

    free (now);
    list->count--;
    return 1;
}
int editItem (ItemList* list, int id){
    if (!list) return 0;
    Item* now = list->first;
    while (now && now->id != id) now = now->next;
    if (now = NULL) return 0;

    char in[250];

    printf("current name: %s\n Enter new name:", now->name);
    if (scanf(" %29[^n]", in) == 1)strcpy(now->name, in);
    
    printf("current description: %s\n Enter new description:", now->description);
    if (scanf(" %249[^n]", in) == 1)strcpy(now->description, in);

    printf("current amount: %d\n Enter new amount:", now->amount);
    int am;
    if (scanf(" %d", &am) == 1) now->amount = am;

    printf("current price: %s\n Enter new price:", now->price);
    float pr;
    if (scanf(" %f", pr) == 1) now->price = pr;

    return 1;    
}

void searchItem(const ItemList* list) {
    if (!list || list->count == 0){
        printf("Empty, nothing to search\n");
        return;
    }
    char searchbuffer[100];
    int ambuffer = 0;
    float prbuffer = 0;

    printf("input search parametr with each string: name/desc, amount and price.");
    printf("name/desc: ");
    scanf(" %99[^\n]", searchbuffer);
    printf("amount (0 to skip)");
    scanf("%d", &ambuffer);
    printf("price (min||= ; 0 to skip)");
    scanf("%f", &prbuffer);

    int found = 0;
    for (Item* now = list->first; now != NULL; now = now->next) {
        int text_ok = (strstr(now->name, searchbuffer) != NULL || strstr(now->description, searchbuffer) != NULL);
        int am_ok = (ambuffer ==0) || (now->amount >= ambuffer);
        int pr_ok = (prbuffer == 0) || (now->price >= prbuffer);

        if (text_ok && am_ok && pr_ok) {
            printf ("id: %d\n", now->id);
            printf ("name: %s\n", now->name);
            printf ("amount(liters): %d\n", now->amount);
            printf ("description: %s\n", now->description);
            printf ("price; %f\n", now->price);
            printf ("—————\n");
            found ++;
        }
    }
    if (found == 0) printf("none found\n");
    else printf("search result: %d\n", found);
}

//С файлом работа
int SaveToFile(const ItemList* list, const char* filename) {
    if (!list || !filename) return -1;
    FILE* file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Cannot open file\n");
        return -1;
    }
    for(Item* now = list->first; now; now = now->next){
        if (fwrite(now, sizeof(Item), 1, file) != 1){
            fclose(file);
            fprintf(stderr, "Saving Error\n");
            return -1;
        }
    }
    fclose(file);
    return 0;
}
int LoadFromFile(ItemList* list, const char* filename) {
    if (!list || !filename) return -1;
    initList(list);

    FILE* file = fopen(filename, "rb");
    if(!file) return 0;

    Item tmp;
    while (fread(&tmp, sizeof(Item), 1, file) == 1){
        tmp.next = NULL;
        tmp.prev = NULL;
        if(!addItem(list, &tmp)){
            fclose(file);
            fprintf(stderr, "mem err\n");
            return -1;
        }
    }
    fclose(file);
    return 0;
}

void PrintList(const ItemList* list) {
    if (!list || list->count == 0) {
        printf("Empty\n");
        return;
    }
    printf("\n_________ Bar card _________\n");
    for (int i = 0; i < list->count; i++) {
        printf("ID: %d\n", list->first[i].id);
        printf("Name: %s\n", list->first[i].name);
        printf("Amount(liters): %d\n", list->first[i].amount);
        printf("Description: %s\n", list->first[i].description);
        printf("Price: %f\n", list->first[i].price);
        //printf("Prise: %f\n", list->first[i].price); //при необходимости расширить вывод
        printf("___________________________\n");
    }
}

