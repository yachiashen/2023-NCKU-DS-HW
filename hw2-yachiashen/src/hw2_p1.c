#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for F-heap
typedef struct Node {
    int key;
    int value;
    int degree;
    int marked;
    struct Node* parent;
    struct Node* child;
    struct Node* next;
    struct Node* prev;
} Node;

// F-heap structure
typedef struct FHeap {
    Node* min;
    int size;
} FHeap;


Node* HashTable[100][100]={NULL};
int HashCnt[100]={0};
// Function to create a new node
Node* createNode(int key, int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->key = key;
    node->value = value;
    node->degree = 0;
    node->marked = 0;
    node->parent = NULL;
    node->child = NULL;
    node->next = node;
    node->prev = node;
    int hashValue = node->value % 100;
    HashTable[hashValue][HashCnt[hashValue]] = node;
    HashCnt[hashValue]++;
    return node;
}

// Function to create an empty F-heap
FHeap* createFHeap() {
    FHeap* heap = (FHeap*)malloc(sizeof(FHeap));
    heap->min = NULL;
    heap->size = 0;
    return heap;
}

// Link two doubly linked lists together
void Link(Node* min1, Node* min2) {
    min1->next->prev = min2;
    min2->next->prev = min1;
    Node* temp = min1->next;
    min1->next = min2->next;
    min2->next = temp;
}

// Consolidate function to merge trees of the same degree
void consolidate(FHeap* heap) {
    int maxDegree = 32;  // Maximum possible degree, adjust if needed
    Node* degreeArray[maxDegree];
    for (int i = 0; i < maxDegree; i++) {
        degreeArray[i] = NULL;
    }

    Node* current = heap->min;
    int numRoots = 0;

    if (current != NULL) {
        numRoots++;
        current = current->next;

        while (current != heap->min) {
            numRoots++;
            current = current->next;
        }
    }

    while (numRoots > 0) {
        int degree = current->degree;
        Node* next = current->next;

        while (degreeArray[degree] != NULL) {
            Node* other = degreeArray[degree];
            if (current->value > other->value) {
                Node* temp = current;
                current = other;
                other = temp;
            }

            // Link other to current
            Link(other, current);

            degreeArray[degree] = NULL;
            degree++;
        }

        degreeArray[degree] = current;

        current = next;
        numRoots--;
    }

    heap->min = NULL;

    for (int i = 0; i < maxDegree; i++) {
        if (degreeArray[i] != NULL) {
            if (heap->min == NULL) {
                heap->min = degreeArray[i];
            } else {
                if (degreeArray[i]->value < heap->min->value) {
                    heap->min = degreeArray[i];
                }
            }
        }
    }
}

// Function to insert a new node into the F-heap
void insert(FHeap* heap, int key, int value) {
    Node* node = createNode(key, value);

    if (heap->min == NULL) {
        heap->min = node;
    } else {
        Link(heap->min, node);
        if (node->value < heap->min->value) {
            heap->min = node;
        }
    }

    heap->size++;
}

// Function to extract the minimum value from the F-heap
void extractMin(FHeap* heap,int printable) {
    Node* minNode = heap->min;

    if(minNode == NULL)
        return;
    
        int hashValue = minNode->value % 100;
        int idx = 0;
        for(;idx < HashCnt[hashValue]; idx++)
            if(HashTable[hashValue][idx] == minNode)
                break;
        for(;idx < HashCnt[hashValue]-1; idx++)
            HashTable[hashValue][idx] = HashTable[hashValue][idx+1];
    HashCnt[hashValue]--;
        if(printable)
            printf("(%d)%d\n",minNode->key,minNode->value);
    if(minNode->next == minNode && minNode->child == NULL)
    {
        free(minNode);
        minNode = NULL;
    }
    else if(minNode->next != minNode && minNode->child == NULL)
    {
        Node* newStart = minNode->next;
        minNode->prev->next = minNode->next;
        minNode->next->prev = minNode->prev;
        free(minNode);
        minNode = newStart;
        Node* temp = newStart->next;
        while(temp!=newStart)
        {
            if(temp->key < minNode->key)
                minNode = temp;
            temp = temp->next;
        }
    }
    else if(minNode->next == minNode && minNode->child != NULL)
    {
        Node* newStart = minNode->child;
        newStart->parent = NULL;
        free(minNode);
        minNode = newStart;
        Node* temp = newStart->next;
        while(temp != newStart)
        {
            if(temp->key < minNode->key)
                minNode = temp;
            temp->parent = NULL;
            temp = temp->next;
        }
    }
    else if(minNode->next != minNode && minNode->child != NULL)
    {
        Node* newStart = minNode->next;
        minNode->next->prev = minNode->prev;
        minNode->prev->next = minNode->next;
        Node* child = minNode->child;
        free(minNode);
        minNode = newStart;
        child->next->prev = newStart->next;
        newStart->next->prev = child->next;
        child->next = newStart;
        newStart->next = child;
        Node* temp = newStart;
        while(temp != newStart)
        {
            if(temp->key < minNode->key)
                minNode = temp;
            temp->parent = NULL;
            temp = temp->next;
        }
    }
    heap->min = minNode;
    return;
}

void decreaseKey(FHeap* heap, int key, int value, int deKey) {
    if(heap->min == NULL)
        return;
    else if(heap->min->key == key && heap->min->value == value)
    {
        extractMin(heap,0);
        return;
    }
    int hashValue = value % 100;
    int idx = 0;
    for(;idx < HashCnt[hashValue]; idx++)
        if(HashTable[hashValue][idx] != NULL && HashTable[hashValue][idx]->value == value && HashTable[hashValue][idx]->key == key)
        {
            break;
        }
    if(idx >= HashCnt[hashValue])
        return;
    Node* decreseNode = HashTable[hashValue][idx];
    decreseNode->key -= deKey;
    if(decreseNode->key < heap->min->key)
        heap->min = decreseNode;
    return;
}

// Function to cut a node from its parent


// Function to delete a node with a given key and value from the F-heap
void deleteNode(FHeap* heap, int key, int value) {
    if(heap->min == NULL)
        return;
    else if(heap->min->key == key && heap->min->value == value)
    {
        extractMin(heap,0);
        return;
    }
    int hashValue = value % 100;
    int idx = 0;
    for(;idx < HashCnt[hashValue]; idx++)
        if(HashTable[hashValue][idx] != NULL && HashTable[hashValue][idx]->value == value && HashTable[hashValue][idx]->key == key)
        {
            break;
        }
    if(idx >= HashCnt[hashValue])
        return;
    Node* delNode = HashTable[hashValue][idx];
    for(;idx < HashCnt[hashValue]-1; idx++)
        HashTable[hashValue][idx] = HashTable[hashValue][idx+1];
    HashCnt[hashValue]--;
    delNode->prev->next = delNode->next;
    delNode->next->prev = delNode->prev;
    free(delNode);
    return;
}


// Function to free the memory allocated for the F-heap
void freeHeap(FHeap* heap) {
    while (heap->min != NULL) {
        extractMin(heap,0);
    }
    free(heap);
}

// Main function to handle input instructions
int main(void) {
    FHeap* heap = createFHeap();

    char ch[10];
    int x, y, val;
    scanf("%s",ch);
    
    while (strcmp(ch,"quit") != 0){
        if(!strcmp(ch,"insert"))
        {
            scanf("%d %d",&x,&val);
            insert(heap,x,val);
        }
        else if(!strcmp(ch,"delete"))
        {
            scanf("%d %d",&x,&val);
            deleteNode(heap, x, val);
        }
        else if(!strcmp(ch,"extract"))
        {
            extractMin(heap, 1);
        }
        else if(!strcmp(ch,"decrease"))
        {
            scanf("%d %d %d", &x, &val, &y);
            decreaseKey(heap, x, val, y);
        }
        else if(!strcmp(ch,"quit"))
        {
            break;
        }
        
        scanf("%s",ch);
    }

    freeHeap(heap);


    return 0;
}

