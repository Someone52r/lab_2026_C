#include "bar.h"

#define DATABASE "bar.dat"

static void printmenu() {
    printf("\n_________Bar database_________\n");
    printf("1. show all\n 2. add new\n 3. delete via id\n 4. edit via id\n 5. search\n 6. save\n 7. load\n 0 to close\n");
    printf("avaiting imput...\n");
}

static int nextid(const ItemList* list) {
    int max;
    for (Item* now = list->first; now; now=now->next){
        if (now->id > max)
            max = now->id;
    }
    return max+1;
}
static void addmanual(ItemList* list){
    Item tmp;
    memset(&tmp, 0, sizeof(tmp));
    tmp.id = nextid(list);

    printf("name: ");
    scanf(" %29[^\n]", tmp.name);
    printf("description: ");
    scanf(" %249[^\n]", tmp.description);
    printf("amount: ");
    scanf(" %d", &tmp.amount);
    printf("price: ");
    scanf(" %f", &tmp.price);

    if (addItem(list, &tmp))
        printf("added №%d\n", tmp.id);
    else printf("add error\n");
}
int main (){
    ItemList list;
    initList(&list);
    LoadFromFile(&list, DATABASE);
    int work;
    do {
        printmenu();
        int n = scanf("%d", &work);
        if (n != 1){
            int c;
            while ((c = getchar()) != '\n' && c != EOF){} //цикл на почистку ввода от всякого ужаса и неправильного импута
            work = -1;
        }
        switch (work){
        case 1:
            PrintList(&list);
            break;
        case 2:
            addmanual(&list);
            break;
        case 3:{
                int id;
                printf("id to delete: \n");
                if (scanf("%d", &id) == 1) {
                    if (deleteItem(&list, id))
                        printf("deleted %d\n", id);
                    else printf("id %d not found\n", id);
                }
            } 
            break;
        case 4:{
                int id;
                printf("id to edit: \n");
                if (scanf("%d", &id) == 1) {
                    if (!editItem(&list, id))
                        printf("id %d not found\n");
                }
            }
            break;
        case 5:
            searchItem(&list);
            break;
        case 6:
            if (SaveToFile(&list, DATABASE) == 0) 
                printf("saved\n");
            break;
        case 7:
            freeList(&list);
            if (LoadFromFile(&list, DATABASE) == 0) 
                printf("loaded\n");
            break;
        case 0:
            printf ("closing\n");
            break;
        default:
            printf("Incorrect imput\n");
            break;
        }
    } while (work != 0);
    freeList(&list);
    return 0;
    
}