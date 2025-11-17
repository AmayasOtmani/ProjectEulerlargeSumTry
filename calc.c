#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "node.h"
struct threadArgObj
{
    struct Node* node;
    int index;
};
struct SumMethodArgs{
    int* sumPtr;
    int index;
};
FILE* fp;
int tab[50];
void* sumNthDigits(struct Node* node,void* args)
{
    struct SumMethodArgs* argsObj = args; 
    char c_val[2];
    strncpy(c_val,node->Number+argsObj->index,1);
    int val = atoi(c_val);
    *(argsObj->sumPtr)+=val;
}
void* getSum(void* args)
{
    struct threadArgObj* argsObj = args;
    int sum = 0;
    struct SumMethodArgs sumParameters;
    sumParameters.index = argsObj->index;
    sumParameters.sumPtr = &sum;
    doForEachNode(argsObj->node,sumNthDigits,(void*)&sumParameters);
    char num[51];
    tab[argsObj->index] = sum;
    printf("sum : %d",sum);
    printf("\tfinished sum for index %d \n",(int)index);
    pthread_exit(NULL);
}
void main()
{
    fp = fopen("./numbers","r");
    if(fp == NULL)
    {
        printf("failed to open file");
        exit(-1);
    }
    struct Node* node = NULL;
    char num[51];
    while(fgets(num,51,fp))
    {
        if(node == NULL)
        {
            node = InitNode(num);
        }else{
            AppendNode(node,num);
        }
    }
    pthread_t ths[50];
    for(int i=0;i<50;i++)
    {
        struct threadArgObj obj;
        obj.node = node;
        obj.index =i;
        pthread_create(&ths[i],NULL,getSum,(void*)&obj);
        pthread_join(ths[i],NULL);
    }
    for(int i=49;i>1;i--)
    {
        int r = tab[i]/10;
        printf("pour %d : r=%d\n",tab[i],r);
        tab[i] -= r*10;
        tab[i-1] += r; 
    }
    tab[0]%=10;
    for(int i=49 ;i>0;i--)
    {
        printf("%d",tab[i]);
    }
    printf("\n");
}