#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "Dict.h"
#include "LinkedList.h"
#include "Scrabble.h"

extern char *strdup(const char *);

struct ScrabbleDict_t
{
  Dict *Dictonary;
};

///////////////////////Fonction de tri pour les chaines de caractere/////////////////////////////

static void swap(char *a, char *b)
{
  assert(a != NULL && b != NULL);
  char tmp = *a;
  *a = *b;
  *b = tmp;
}

static void heapify(char *arr, size_t length, size_t i)
{
  size_t largest = i;
  size_t left = 2 * i;
  size_t right = 2 * i + 1;

  if (left < length && arr[left] > arr[largest])
    largest = left;

  if (right < length && arr[right] > arr[largest])
    largest = right;

  if (largest != i)
  {
    swap(&arr[i], &arr[largest]);
    heapify(arr, length, largest);
  }
}

static void heapsort(char *arr, size_t length)
{

  for (int i = (length / 2); i >= 0; i--)
    heapify(arr, length, i);

  for (int i = (length - 1); i >= 0; i--)
  {
    swap(&arr[0], &arr[i]);
    heapify(arr, i, 0);
  }
}
//////////////////////////////////////////////////////////////////////////////////////////

///////////////////////Fonction utilisee dans findLongestWord/////////////////////////////
static char *findValid(ScrabbleDict *sd, List *set)
{

  Node *currNode = llHead(set);
  Node *nextNode = NULL;
  while (currNode)
  {
    nextNode = llNext(currNode);
    char *data = dictSearch(sd->Dictonary, (char *)llData(currNode));
    if (data != NULL)
    {
      return data;
    }
    currNode = nextNode;
  }
  return NULL;
}

static List *generateSubset(char *set, int setSize, int subsetSize)
{
  List *ls = llCreateEmpty();
  if (setSize == subsetSize)
  {
    llInsertLast(ls, llCreateNode(strdup(set)));
    return ls;
  }

  char currStr[subsetSize + 1];
  int index[subsetSize];
  for (int i = 0; i < subsetSize; i++)
  {
    index[i] = i;
  }
  int i = subsetSize - 1;

  while (index[0] != ((int)setSize - subsetSize))
  {
    for (int j = 0; j < subsetSize; j++)
    {
      currStr[j] = set[index[j]];
    }
    currStr[subsetSize] = '\0';
    llInsertLast(ls, llCreateNode(strdup(currStr)));
    if (index[i] == setSize - 1)
    {
      while (index[i] - 1 == index[i - 1])
      {
        i--;
      }
      index[i - 1] += 1;
      while (i < subsetSize - 1)
      {
        index[i] = index[i - 1] + 1;
        i++;
      }
      if (index[i] != index[i - 1] + 1)
      {
        index[i] = index[i - 1] + 1;
      }
    }
    else
    {
      index[i]++;
    }
  }
  for (int j = 0; j < subsetSize; j++)
  {
    currStr[j] = set[index[j]];
  }
  llInsertLast(ls, llCreateNode(strdup(currStr)));
  return ls;
}
/////////////////////////////////////////////////////////////////////////////////////////////////

ScrabbleDict *scrabbleCreateDict(List *words)
{

  Dict *dictionary = dictCreateEmpty();
  Node *currNode = llHead(words);
  Node *nextCurrNode = NULL;
  while (currNode)
  {
    nextCurrNode = llNext(currNode);
    char *currData = llData(currNode);
    char *currKey = strdup(currData);
    heapsort(currKey, strlen(currKey));
    dictInsert(dictionary, currKey, currData);
    currNode = nextCurrNode;
    free(currKey);
  }
  ScrabbleDict *dict = malloc(sizeof(ScrabbleDict));
  if (!dict)
  {
    return NULL;
  }
  dict->Dictonary = dictionary;
  return dict;
}

void scrabbleFreeDict(ScrabbleDict *sd)
{
  dictFree(sd->Dictonary);
  free(sd);
}

char *scrabbleFindLongestWord(ScrabbleDict *sd, const char *letters)
{
  List *currSet;
  size_t lettersSize = strlen(letters);
  heapsort((char *)letters, lettersSize);
  for (size_t i = lettersSize; i > 0; i--)
  {
    currSet = generateSubset((char *)letters, lettersSize, i);
    char *solution = findValid(sd, currSet);
    if (solution != NULL)
    {
      llFreeData(currSet);
      return solution;
    }
    llFreeData(currSet);
  }
  return NULL;
}