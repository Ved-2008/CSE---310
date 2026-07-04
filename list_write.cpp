//Name - Vedika 
#include "list_read.h"
#include "list_write.h"
#include <stdio.h>
#include <stdlib.h>

void listRelease(LIST *pLIST)
{
    NODE *pNODE, *temp;

    if (pLIST == NULL){
        fprintf(stderr, "Error in listRelease: NULL list\n");
        exit(0);
    }

    pNODE = pLIST->head;

    while (pNODE != NULL){
        temp = pNODE;
        pNODE = pNODE->next;
        free(temp);
    }

    pLIST->head = NULL;
    pLIST->tail = NULL;
    pLIST->length = 0;
}


NODE * listInsert(LIST *pLIST, double key)
{
    NODE *pNODE;

    if (pLIST == NULL){
        fprintf(stderr, "Error in listInsert: NULL list\n");
        exit(0);
    }

    pNODE = (NODE *)malloc(sizeof(NODE));

    if (pNODE == NULL){
        fprintf(stderr, "Error in listInsert: malloc failed\n");
        exit(0);
    }

    pNODE->key = key;
    pNODE->next = pLIST->head;

    pLIST->head = pNODE;

    if (pLIST->length == 0){
        pLIST->tail = pNODE;
    }

    pLIST->length++;

    return pNODE;
}


NODE * listAppend(LIST *pLIST, double key)
{
    NODE *pNODE;

    if (pLIST == NULL){
        fprintf(stderr, "Error in listAppend: NULL list\n");
        exit(0);
    }

    pNODE = (NODE *)malloc(sizeof(NODE));

    if (pNODE == NULL){
        fprintf(stderr, "Error in listAppend: malloc failed\n");
        exit(0);
    }

    pNODE->key = key;
    pNODE->next = NULL;

    if (pLIST->length == 0){
        pLIST->head = pNODE;
        pLIST->tail = pNODE;
    }
    else{
        pLIST->tail->next = pNODE;
        pLIST->tail = pNODE;
    }

    pLIST->length++;

    return pNODE;
}


NODE * listDelete(LIST *pLIST, double key)
{
    NODE *current, *previous;

    if (pLIST == NULL){
        fprintf(stderr, "Error in listDelete: NULL list\n");
        exit(0);
    }

    current = pLIST->head;
    previous = NULL;

    while (current != NULL){

        if (current->key == key){

            if (previous == NULL){
                pLIST->head = current->next;
            }
            else{
                previous->next = current->next;
            }

            if (current == pLIST->tail){
                pLIST->tail = previous;
            }

            pLIST->length--;

            current->next = NULL;
            return current;
        }

        previous = current;
        current = current->next;
    }

    fprintf(stdout,
            "Warning in listDelete: Key %lf not in list\n",
            key);

    return NULL;
}
