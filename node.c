#include "node.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void doForEachNode(struct Node* Start, void* (*Action)(struct Node*, void*), void* args) {
    struct Node* current = Start;
    while(current) {
        Action(current, args);
        current = current->next;
    }
}
void AppendNode(struct Node* Start,char* Number)
{
        struct Node* NewNode = (struct Node*)malloc((int)sizeof(struct Node));
        if(Number != NULL)
        {
            strncpy(NewNode->Number, Number, 50);
        }
    struct Node* current = Start;

    while(current -> next != NULL)
    {
        current = current -> next; 
    }
    current->next = NewNode;
}
struct Node* InitNode(char* Number)
{
    struct Node* NewNode = (struct Node*)malloc((int)sizeof(struct Node));
    NewNode -> next = NULL;
    strncpy(NewNode->Number, Number, 50);
    NewNode->Number[50-1] = '\0'; // ensure null termination
    NewNode->next = NULL;    
    strncpy(NewNode->Number, Number, 50);

    return NewNode;
}
void displayNode(struct Node* node)
{
    int i=1;
    struct Node* cur = node;
    while(cur != NULL)
    {
        printf("line %d : %s\n",i,cur->Number);
        cur = cur->next;
        i++;
    }
}