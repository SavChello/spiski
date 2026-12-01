typedef int listElem_t;

#pragma once

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>


// TODO: use UPPERCASE for constants
// FIXME: static const instead of pure const
const int poizon = -999999;
const char* logs = "logs.txt";
const char* graph_dot = "graph.dot";

// TODO: do not declare #define-s in header if it is not necessary
#define ASSERT_OK(list) assert(listVerify(list) == ALL_OK)
#define LIST_INIT(list, camp) listInit(&list, camp ON_DBG(, __FILE__, #list, __LINE__))
#define TABLE_CELL_B(type) "<td><b>" type "</b></td>"
#define TABLE_CELL(type) "<td>" type "</td>"
#define SETTINGS_NODE(color, name) name "_NODE [shape=box, style=\"rounded,filled\", fillcolor=\"" color "\", label=\"" name "\"];\n"
#define SETTINGS_TABLE(bd, cl, sp, pd) "[shape=none, margin=0, label=<\n<table border=\"" bd "\" cellborder=\"" cl "\" cellspacing=\"" sp "\" cellpadding=\"" pd "\" "
#define ORANGE "#FFB266"
#define PURPLE "#B299FF"
#define GREEN  "#99FF99"
#define BLUE   "#80CCFF"
#define PINK   "#FF99FF"

#ifdef DEBUG
// fflush


#define LOG_CLEAR do {\
    FILE* file = fopen(logs, "w"); \
    fclose(file); } while(0) 
#define ON_DBG(...) __VA_ARGS__
#else
#define ON_DBG(...)
#endif

// FIXME: enum mangling, codestyle (wrongs_t ? list_err_t?)
// Try to use lists with stack and you will understand why
// enum mangling is needed =)
enum wrongs {
    ALL_OK,
    LIST_OVERFLOW,
    LIST_UNDERFLOW,
    LIST_NULL,
    DATA_NULL,
    WRONG_TYPE
};

struct elem_t {
    listElem_t data;
    ssize_t next;
    ssize_t prev;
};

struct list_t {
    #ifdef DEBUG 
    const char* file;
    const char* name;
    int line;
    #endif

    elem_t* elems;

    ssize_t size;
    ssize_t capacity;
    ssize_t next_free;
};

wrongs       listInit(list_t* list, int capacity ON_DBG(, const char* filename, const char* var_name, int line));
wrongs       listDestruct(list_t* list);
listElem_t   freeGet(list_t* list);
wrongs       freePush(list_t* list, int i);
wrongs       listPush(list_t* list, listElem_t elem, int i);
listElem_t   listPop(list_t* list, int i);
wrongs       listExpansion(list_t* list);
wrongs       listDecrease(list_t* list);
wrongs       listFillpoizon(list_t* list, int start_fill, int end_fill);
void         printfWrongs(enum wrongs wrong, list_t* list, FILE* file);
void         listDump(list_t* list, int i);
wrongs       listVerify(list_t* list);
void         listGraph(list_t* list);
bool         is_poizon(listElem_t elem);



