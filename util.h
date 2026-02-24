#ifndef UTIL_H
#define UTIL_H

#define POS(x,y,colms) (1*(x*colms+y)) //may need to replace 1 with sizeOf(double)

void *allocateArray(int rows,int columns);

typedef struct{
    int max_size; //current maximum possible size of the list
    int max_element_size; //max size of any element.
    void* data; //the "list" of data
    int size; //current number of elements
}List;

int listInit(List* l, int max_elmt_size);

void listAddEnd(List* l, void* elmt);

void *listGet(List* l, int index);

#endif