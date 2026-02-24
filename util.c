#include <stdlib.h>
#include <string.h>
#include "util.h"
#include <stdio.h>

#define POS(x,y,colms) (1*(x*colms+y)) //1 may become sizeOf(double)

void *allocateArray(int rows, int columns){

    double *newArray = malloc(sizeof(double) * (rows * columns));

    return newArray;
}
//int listInit(List* l, int max_elmt_size);
int listInit(List* l, int max_elmt_size){

    //printf("We are in initlist... neat \n");
    //printf("BTW: max_elmt_size is: %d \n", max_elmt_size);
    void *tmp = malloc(max_elmt_size * 10);
    //printf("and we malloced the 10 elements..... \n");
    if(!tmp){ //see if memory was actually alocated
        return 0; //if not return 0
    }

    (l)->data = tmp; //otherwise update the address pointed to for l's data;
    (l)->size = 0; //and set up the needed values
    (l)->max_element_size = max_elmt_size;
    (l)->max_size = 10;
    //printf("now we are about to leave ListInit, so everything should have been initialized... \n");

    return 1; //and return 1
    
}

void listAddEnd(List* l, void* elmt){

    //printf("Adding an element, our size is: %d", l->size );
    int offset = l->size * l->max_element_size;
    
    if((l)->size == (l)->max_size ){
        //printf("WE DOUBLED WOW!!! \n");
        int newSize = (l)->max_size * 2; //double the size of max_size
        l->max_size = newSize;
        void* newData = malloc((l)->max_element_size * newSize); //allocate that amount of memory
        memcpy(newData,(l)->data, (l)->size * (l)->max_element_size); //copy the data we have into the new longer list
        free((l)->data); //free the old data 
        (l)->data = newData; //point to that new longer list.

    }

    l->data = ((char*) l->data) + (offset); //add the offset to the pointer [Example:4000 -> 4004]
    
    memcpy(l->data,elmt, l->max_element_size); //copy the bits from elmt to the postion within list l.

    l->data = ((char*) l->data) - (offset); //undo the offset [Example: 4004 -> 4000]

    l->size = l->size + 1; //increment the size;


}

void *listGet(List* l, int index){
    char *billy = l->data;
    int offset = l->max_element_size * index;
    billy = billy + offset;
    return billy;
}