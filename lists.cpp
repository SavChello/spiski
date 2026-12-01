#include "lists.h"

wrongs listInit(list_t* list, int capacity
                ON_DBG(, const char* filename, const char* var_name, int line)) {
    #ifdef DEBUG
    LOG_CLEAR;
    // FIXME: if list is NULL => segmentation fault
    list->file = filename;
    list->name = var_name;
    list->line = line;
    #endif

    if (capacity == 0)
        capacity = 1;
    if (capacity < 0 || list == NULL)
        return WRONG_TYPE;

    list->elems = (elem_t*)calloc(capacity + 1, sizeof(elem_t));

    list->capacity = capacity;
    
    for (ssize_t i = 1; i <= capacity; i++) {
        list->elems[i].data = poizon;
        list->elems[i].next = i + 1;
        list->elems[i].prev = -1;
    }
    list->elems[capacity].next = 0;
    list->size = 0;
    list->next_free = 1;

    ASSERT_OK(list);
    return ALL_OK;
}


wrongs listDestruct(list_t* list) {
    if (!list && list->elems != NULL) {
        for (ssize_t i = 0; i < list->capacity + 1; i++) { list->elems[i].data = poizon; }
        free(list->elems);
    }
    return ALL_OK;
}

listElem_t freeGet(list_t* list) { 
    assert(list);
    int temp = list->next_free;
    if (temp == 0) return 0;

    list->next_free = list->elems[temp].next;
    return temp;
}

wrongs freePush(list_t* list, int i) {
	// FIXME: assert
    list->elems[i].data = poizon;
    list->elems[i].prev = -1;
    list->elems[i].next = list->next_free;
    list->next_free = i;
    return ALL_OK;
}

wrongs listPush(list_t* list, listElem_t elem, int i) {
    ASSERT_OK(list);
    i--;     // for reading type in main
    if (i < 0 || i > list->capacity || list->elems[i].prev == -1) return WRONG_TYPE;
    int new_index = freeGet(list);
    if (new_index == 0) {
        listExpansion(list);
        int new_index = freeGet(list);
    }
    list->elems[new_index].data = elem;

    int temp = list->elems[i].next;
    list->elems[new_index].next = temp;
    list->elems[new_index].prev = i;

    list->elems[i].next = new_index;
    list->elems[temp].prev = new_index;

    list->size++;

    ASSERT_OK(list);
    return ALL_OK;
}

// if(Poison)
listElem_t listPop(list_t* list, int i) {
    ASSERT_OK(list); // assert_stack (func)
    if (i <= 0 || i > list->capacity || list->elems[i].prev == -1) return poizon;

    listElem_t elem = list->elems[i].data;

    int temp1 = list->elems[i].prev;
    int temp2 = list->elems[i].next;
    list->elems[temp1].next = temp2;
    list->elems[temp2].prev = temp1;
    list->size--;
    freePush(list, i);
    ASSERT_OK(list);
    return elem;
}

// 
wrongs listExpansion(list_t* list) {
    ASSERT_OK(list);
    elem_t* temp = (elem_t*)realloc(list->elems, (list->capacity * 2 + 2) * sizeof(elem_t));
    if (temp == NULL)
        return LIST_UNDERFLOW;

    list->capacity = list->capacity * 2;
    list->elems = temp;

    ASSERT_OK(list);
    return listFillpoizon(list, list->capacity / 2, list->capacity);
}

wrongs listFillpoizon(list_t* list, int start_fill, int end_fill) {
    ASSERT_OK(list);
    if (end_fill > list->capacity + 1) return LIST_OVERFLOW;

    for (int i = start_fill; i < end_fill; i++) {
        list->elems[i].data = poizon;
    }
    ASSERT_OK(list);
    return ALL_OK;
}

void printfWrongs(enum wrongs wrong, list_t* list, FILE* file) {
    const char* wrong_name; // not init ?
    switch (wrong) {
        case (ALL_OK): wrong_name = "false alarm"; break;
        case (LIST_OVERFLOW): wrong_name = "overflow"; break;
        case (LIST_UNDERFLOW): wrong_name = "underflow"; break;
        case (LIST_NULL): wrong_name = "pointer is null"; break;
        case (DATA_NULL): wrong_name = "data is null"; break;
        case (WRONG_TYPE): wrong_name = "wrong type in program"; break;
        default: assert(0 && "Non trivial case");
    }
    fprintf(file, "list_t \"%s\" [%p] created by %s at %d with WRONG [%s]\n", list->name,
                                                                        (void*)list,
                                                                        list->file,
                                                                        list->line,
                                                                        wrong_name);

}

void listDump(list_t* list, int i) {
    FILE* dump = fopen(logs, "a");
    // handle fopen's errors
    fprintf(dump, "list_t \"%s\" [%p] created by %s at %d {\n", list->name,
                                                                (wrongs*)list,
                                                                list->file,
                                                                list->line);
    fprintf(dump, "        ints:\n");
    for (ssize_t i = 0; i < list->capacity; i++) fprintf(dump, "[%3.0zd]", i);
    fprintf(dump, "\n        data:\n");
    for (ssize_t i = 0; i < list->capacity; i++) {
        if (list->elems[i].data == poizon) fprintf(dump, "[PZN]");
        else fprintf(dump, "[%3.0d]", list->elems[i].data);
    }
    fprintf(dump, "\n|tail|  next:\n");
    for (ssize_t i = 0; i < list->capacity; i++) fprintf(dump, "[%3.0zd]", list->elems[i].next);
    fprintf(dump, "\n|head|  prev:\n");
    for (ssize_t i = 0; i < list->capacity; i++) fprintf(dump, "[%3.0zd]", list->elems[i].prev);
    fprintf(dump, "\n[next_free] = [%3.0zd]  [list size] = [%3.0zd]\n}\n", list->next_free, list->size);

    fclose(dump);

}

wrongs listVerify(list_t* list) {
	// FIXME: listVerify doesn't need to log, it
	// just checks stack and returns the corresponding error
    FILE* file = fopen(logs, "a");

    if (list == NULL) {
        printfWrongs(LIST_NULL, list, file);
        fclose(file);
        return LIST_NULL;
    }
    if (list->elems == NULL) {
        printfWrongs(DATA_NULL, list, file);
        fclose(file);
        return DATA_NULL;
    }
    if (list->elems[0].prev == -1 || list->capacity == -1 || list->capacity < list->elems[0].prev) {
        printfWrongs(LIST_UNDERFLOW, list, file);
        fclose(file);
        return LIST_UNDERFLOW;
    }

    fclose(file);
    return ALL_OK;

}

void listGraph(list_t* list) {
	// FIXME: assert
    const char* color = PINK;
    const char* status = "SRVC";
    int data_val = 0;
    FILE* graph = fopen("lst.dot", "w");
    fprintf(graph, "digraph G {\nrankdir=LR;\n"
        "SUMMARY_TABLE " SETTINGS_TABLE("1", "1", "0", "4") 
        ">\n<tr>" TABLE_CELL_B("idx")  
                  TABLE_CELL_B("data") 
                  TABLE_CELL_B("next") 
                  TABLE_CELL_B("prev") 
                  TABLE_CELL_B("status") "</tr>\n");
    
    for (ssize_t i = 0; i <= list->capacity; i++) {
        if (i == 0) ;
        else if (list->elems[i].prev == -1) status = "FREE"; 
        else status = "USED";
        if (list->elems[i].prev != -1) data_val = list->elems[i].data;
        else data_val = 0;
        
        fprintf(graph, "<tr>" TABLE_CELL("%zd") 
                              TABLE_CELL("%d") 
                              TABLE_CELL("%zd")
                              TABLE_CELL("%zd") 
                              TABLE_CELL("%s"), 
                i, data_val, list->elems[i].next, list->elems[i].prev, status);
    }
    fprintf(graph, "</tr>\n</table>\n>];\n\n{ rank=same; ");
    for (ssize_t i = 0; i <= list->capacity; i++) fprintf(graph, "node%zd; ", i);

    fprintf(graph, "}\n\n"  SETTINGS_NODE(ORANGE, "HEAD")
                            SETTINGS_NODE(PURPLE, "TAIL")
                            SETTINGS_NODE(GREEN,  "FREE"));

    for (ssize_t i = 0; i <= list->capacity; i++) {
        if (i == 0) ;
        else if (i == list->elems[0].next)  color = ORANGE;
        else if (i == list->elems[0].prev)  color = PURPLE;
        else if (list->elems[i].prev == -1) color = GREEN; 
        else                                color = BLUE;

        fprintf(graph, "node%zd " SETTINGS_TABLE("0", "1", "0", "4") "bgcolor=\"%s\">\n", i, color); 
        fprintf(graph, "<tr><td colspan=\"2\">INDEX = %zd</td></tr>\n<tr><td colspan=\"2\">DATA = ", i);

        if (list->elems[i].prev == -1) fprintf(graph, "PZN");
        else fprintf(graph, "%d", list->elems[i].data);
        
        fprintf(graph, "</td> </tr>\n<tr>" 
                    TABLE_CELL("NEXT = %zd") 
                    TABLE_CELL("PREV = %zd") 
                    "</tr>\n</table>\n>];\n", list->elems[i].next, list->elems[i].prev);
    }

    fprintf(graph, "\nSUMMARY_TABLE -> node0 [style=invis];\n\n"
                     "HEAD_NODE -> node%zd;\n"
                     "TAIL_NODE -> node%zd;\nFREE_NODE -> node%zd;\n\n", 
            list->elems[0].next, list->elems[0].prev, list->next_free);

    for (ssize_t i = 0; i <= list->capacity; i++) fprintf(graph, "node%zd -> node%zd [color=\"black\"];\n", i, list->elems[i].next);
    

    fprintf(graph, "}\n");
    fclose(graph);
    // FIXME: check system's return value
    system("dot -Tpng lst.dot -o lst_dump.png");
}

bool is_poizon(listElem_t elem) {
    if (elem == poizon)
        return true;
    return false;
}
