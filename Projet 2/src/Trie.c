#include <stdlib.h>
#include <string.h>
#define NB_ALPHABET 26

#include "Dict.h"

typedef struct Node_t NodeT;

struct Node_t
{
    size_t key;
    void *data;
    NodeT *childs[NB_ALPHABET];
};

struct Dict_t
{
    size_t NbKeys;
    NodeT *root;
};

static NodeT *creatNode(char key, void *data)
{
    NodeT *n = (NodeT *)malloc(sizeof(NodeT));
    if (n == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < NB_ALPHABET; i++)
    {
        n->childs[i] = NULL;
    }

    n->data = data;
    n->key = key;

    return n;
}

Dict *dictCreateEmpty()
{
    Dict *d = (Dict *)malloc(sizeof(Dict));
    if (d == NULL)
    {
        return NULL;
    }

    d->root = creatNode('/', NULL);
    d->NbKeys = 0;

    return d;
}

size_t dictNbKeys(Dict *d)
{
    return d->NbKeys;
}

void dictInsert(Dict *d, const char *key, void *data)
{

    int size = strlen(key);
    int i, index;
    NodeT *Nroot = d->root;

    for (i = 0; i < size; i++)
    {
        index = (int)key[i] - 'a';

        if (Nroot->childs[index] == NULL)
        {
            NodeT *n = creatNode(key[i], NULL);
            Nroot->childs[index] = n;
        }

        d->NbKeys++;
        Nroot = Nroot->childs[index];
    }

    Nroot->data = data;
}

int dictContains(Dict *d, const char *key)
{
    NodeT *root = d->root;
    int index;

    for (size_t i = 0; i < strlen(key); i++)
    {
        index = (int)key[i] - 'a';
        if (root->childs[index] == NULL)
        {
            return 0;
        }
        root = root->childs[index];
    }
    return (root->data != NULL);
}

void *dictSearch(Dict *d, const char *key)
{
    NodeT *root = d->root;
    int index;

    for (size_t i = 0; i < strlen(key); i++)
    {
        index = (int)key[i] - 'a';
        if (root->childs[index] == NULL)
        {
            return NULL;
        }
        root = root->childs[index];
    }
    return root->data;
}

static void freeNode(NodeT *root)
{

    for (int i = 0; i < NB_ALPHABET; i++)
    {
        if (root->childs[i] != NULL)
        {
            freeNode(root->childs[i]);
        }
        else
        {
            //free(root);
        }
    }
}

void dictFree(Dict *d)
{

    freeNode(d->root);
    free(d);
}

static void getLastNode(NodeT *root, char *letters, NodeT **LastNode)
{

    int size = strlen(letters);
    if (root->data != NULL)
    {
        *LastNode = root;
    }

    for (int i = 0; i < size; i++)
    {
        if (root->childs[(int)letters[i] - 'a'] != NULL)
        {
            getLastNode(root->childs[(int)letters[i] - 'a'], letters + 1, LastNode);
        }
    }
}

void *dictSearchLongest(Dict *d, const char *letters)
{

    NodeT *tempRoot = d->root;
    NodeT *LastNode = NULL;
    int size = strlen(letters);
    char *copyLetters = NULL;
    strcpy(copyLetters, letters);

    if (size == 0)
        return tempRoot->data;

    getLastNode(tempRoot, copyLetters, &LastNode);

    return LastNode->data;
}