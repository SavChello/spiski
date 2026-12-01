#include "lists.h"

// TODO: build script
// FIXME: compilation error

int main() {
    list_t list;
    
    LIST_INIT(list, 10);
    
    listPush(&list, 11, 1);
    listPush(&list, 33, 2);
    listPush(&list, 44, 3);
    listPush(&list, 22, 2);
    listPush(&list, 55, 4);
    listElem_t x = listPop(&list, 1);
    
    //listPush(&list, 66, 1);
    listGraph(&list);
    listDestruct(&list);
}
