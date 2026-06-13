#ifndef LINKEDLIST_H
#define LINKEDLIST_H

typedef struct node{

    /*data is a pointer to anything*/
    void* data;
    /*Pointer to a node that will represent the next node in the list*/
    struct node* next;
    
} NODE;

typedef struct linkedList{

    /*Keeps track of first node in linked list*/
    NODE* head;
    /*Keeps track of list length*/
    int count;
    /*NODE* tail;*/

}LINKEDLIST;

typedef void (*FP) (void* data);

LINKEDLIST* createLinkedList();

void insertStart(LINKEDLIST* list, void* newEntry);
void insertEnd(LINKEDLIST* list, void* newEntry);

void removeStart(LINKEDLIST* list);
void* removeStart2(LINKEDLIST* list);

void removeEnd(LINKEDLIST* list);
void* removeEnd2(LINKEDLIST* list);

void printData(void* data);
void printLinkedList(LINKEDLIST* list, FP fun);

void freeData(void* data);
void freeLinkedList(LINKEDLIST* list, FP fun);

int listLengthCalc(LINKEDLIST* list);

#endif