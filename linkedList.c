#include <stdio.h>
#include <stdlib.h>

#include "linkedList.h"

/*This creates the list*/
LINKEDLIST* createLinkedList(){

    LINKEDLIST* list = (LINKEDLIST*)malloc(sizeof(LINKEDLIST));
    /*The head points to nothing as there are currently no nodes. This part is important*/
    list->head = NULL;
    list->count = 0;

    return list;
}

/*Adds node at start of linked list. d is value we want to store*/
void insertStart(LINKEDLIST* list, void* newEntry){

    /*Create new node*/
    NODE* newNode = (NODE*)malloc(sizeof(NODE));
    /*Assign data variable to what data we want to store*/
    newNode->data = newEntry;
    /*New node's next will point to what head's next was previously pointing to (the previous first node)*/
    newNode->next = list->head;

    /*Head's next will point to the newly created node*/
    list->head = newNode;

    /*Increases the number of nodes by 1*/
    list->count++;
}

/*Adds node at start of linked list. newEntry is value we want to store*/
void insertEnd(LINKEDLIST* list, void* newEntry){

    /*Create a pointer to keep track of where we currently are in the list. Sets starting point to head*/
    NODE* current = list->head;
    /*Creates the new node and allocates the memory for the new node*/
    NODE* newNode = (NODE*)malloc(sizeof(NODE));
    
    if (newNode == NULL) {
        /* Exit function if memory allocation error occurs */
        return;
    }
    /*Increases the number of nodes by 1*/
    list->count++;

    /*Assign data variable to what data we want to store*/
    newNode->data = newEntry;
    /*Make the new node point to NULL as it is now the last node in the list*/
    newNode->next = NULL;

    /* If the list is empty make head point to the new node (i.e new node becomes the first node) */
    if (list->head == NULL) {
        list->head = newNode;
        return;
    }

    /*Whilst not at the last node run the loop*/
    while(current->next != NULL){
        /*The new current node is updated by going to the node next in line*/
        current = current->next;
    }

    /*Makes the old last node point to the new last node*/
    current->next = newNode;
}

/*Removes the node at the start of the list and frees its memory instantly*/
void removeStart(LINKEDLIST* list){

    NODE* temp;

    if (list->head == NULL) {
        printf("List already empty\n");  
    }

    /*Make a copy/temp version of the head pointer and assign it to the current head of the list. Preserves reference to first node*/
    temp = list->head;
    /*Make head point to the next (second) element, effectively removing the first node. The previously second node is now first*/
    list->head = list->head->next;

    free(temp->data);
    /* Free the actual first node itself */
    free(temp);

    /*Decreases the number of nodes by 1*/
    list->count--;
}

/*Removes the node at the start of the list and returns a pointer to it's data. The node and its data is not in list anymore but is still accessible*/
void* removeStart2(LINKEDLIST* list){

    NODE* temp;
    void* copy;

    /* Checks that the list isn't empty */
    if (list->head != NULL) {
        /*Make a copy/temp version of the head pointer and assign it to the current head of the list. Preserves reference to first node*/
        temp = list->head;
        /*Make head point to the next (second) element, effectively removing the first node. The previously second node is now first (the head)*/
        list->head = list->head->next;
        
        /*Decreases the number of nodes by 1*/
        list->count--;

        /* Clears the next pointer of the removed node (optional) */
        temp->next = NULL;

        /* Makes a copy of the original now removed first node and then frees this intial first node*/
        copy = temp->data;
        free(temp);

        /*Returns a pointer to the original node*/
        return copy; 
    }
    else{
        return NULL;  
    }
}

/*Removes the node at the end of the list and frees its memory instantly*/
void removeEnd(LINKEDLIST* list){

    /*Creates a pointer to keep track of the curren position in the list. Intially points to first node*/
    NODE* current = list->head;
    /*Intially set to null as at the start of the list there is no node before the first*/
    NODE* previous = NULL;

    if (list->head == NULL) {
        printf("List already empty\n");  
    }

    /*Iterates until it reaches the last node*/
    while(current->next != NULL){
        previous = current;
        current = current->next;
    }
    /*Sets previous's next pointer to NULL, removing the last node from the list*/
    previous->next = NULL;
    /*Decreases the number of nodes by 1*/
    list->count--;
    /*Frees the memory allocated to the previous last node*/
    free(current->data);
    free(current);
}

/*Removes the node at the end of the list and returns a pointer to it's data. The node and it's data is not in list anymore but is still accessible*/
void* removeEnd2(LINKEDLIST* list){

    /*Creates a pointer to keep track of the curren position in the list. Intially points to first node*/
    NODE* current = list->head;
    /*Intially set to null as at the start of the list there is no node before the first*/
    NODE* previous = NULL;
    /*Creates a pointer to store the last node which will be returned by function*/
    void* temp;

    /*Checks that the lists isn't empty*/
    if(current != NULL){

        /*Iterates until it reaches the last node*/
        while(current->next != NULL){
            previous = current;
            current = current->next;
        }
        /*Sets previous's next pointer to NULL, removing the last node from the list*/
        previous->next = NULL;
        /*Decreases the number of nodes by 1*/
        list->count--;

        /*temp points to current's data (the last node)*/
        temp = current->data;

        /*Memory leak when this happens*/
        free(current);
        /*Retrun the temp pointer so the last node's data can still be accessed*/
        return temp;
    }
    else{
        /*Return NULL if list is empty*/
        return NULL; 
    }
}

/*Function that actually does the printing. Passed to printLinkedList function when called.*/
void printData(void* data){

    /*Change data types to print whatever you want*/
    int* num = (int*)data;

    printf("%d\n", *num);
}

void printLinkedList(LINKEDLIST* list, FP fun){

    NODE* current = list->head;

    while(current != NULL){
        /*Call print data function*/
        (*fun)(current->data);
        /*Move to the next node*/
        current = current->next;
    }
}

void freeData(void* data){

    free(data);
}

/*Frees all of the memory associated with the linked list*/
void freeLinkedList(LINKEDLIST* list, FP fun){

    NODE* next;
    NODE* current = list->head;

    /*Iterates through and frees all nodes*/
    while(current != NULL){
        (*fun)(current->data);
        next = current->next;
        free(current);
        current = next;
    }
    /*Finally frees the linked list struct itself*/
    free(list);
}

/*Alternate way to calculate the length (how many nodes) of the linked list*/
int listLengthCalc(LINKEDLIST* list){

    int length = 0;
    NODE* current = list->head;

    /*Whilst not at the last node add 1 to the length value and move to the next node*/
    while(current != NULL) {
        length = length + 1;
        current = current->next;
    }

    return length;
}