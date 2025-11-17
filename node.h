struct Node
{
    char Number[51];
    struct Node* next;
};
void doForEachNode(struct Node* Start,void* (*Action)(struct Node*,void*),void* args);
void AppendNode(struct Node* Start,char* Number);
struct Node* InitNode(char* Number);
void displayNode(struct Node*);
void destroyNode(struct Node*);