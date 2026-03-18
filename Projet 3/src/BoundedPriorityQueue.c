#include "BoundedPriorityQueue.h"
#include <assert.h>
#include <stdlib.h>

/*************************************/
/*          Fonction Annexe          */
/*************************************/

typedef struct Item_t
{
  size_t data;
  double key;
} Item;

static void swap(Item *a, Item *b)
{
  assert(a != NULL && b != NULL);
  Item tmp = *a;
  *a = *b;
  *b = tmp;
}

static void heapify(Item *arr, size_t length, size_t i)
{
  size_t parent = i;
  size_t left = (2 * i) + 1;
  size_t right = (2 * i) + 2;
  if (left < length && arr[left].key > arr[parent].key)
  {
    parent = left;
  }

  if (right < length && arr[right].key > arr[parent].key)
  {
    parent = right;
  }

  if (parent != i)
  {
    swap(&arr[i], &arr[parent]);
    heapify(arr, length, parent);
  }
}

/*************************************/
/*       Fin fonction Annexe         */
/*************************************/

/*************************************/
/*   Fonction de queue a prioriter   */
/*************************************/
struct bounded_priority_queue_t
{
  size_t Capacity;
  size_t size;
  Item *array;
};

BoundedPriorityQueue *bpqCreate(size_t capacity)
{
  BoundedPriorityQueue *bpq = (BoundedPriorityQueue *)malloc(sizeof(BoundedPriorityQueue));
  if (!bpq)
  {
    return NULL;
  }

  bpq->array = (Item *)malloc(capacity * sizeof(Item));
  if (!bpq->array)
  {
    free(bpq);
    return NULL;
  }

  bpq->Capacity = capacity;
  bpq->size = 0;
  return bpq;
}

void bpqFree(BoundedPriorityQueue *bpq)
{
  assert(bpq != NULL);
  if (bpq->array != NULL)
  {
    free(bpq->array);
  }
  free(bpq);
}

bool bpqInsert(BoundedPriorityQueue *bpq, double key, size_t value)
{

  if (bpq->size == bpq->Capacity)
  {
    return false;
  }

  bpq->array[bpq->size].data = value;
  bpq->array[bpq->size].key = key;

  size_t i = bpq->size;
  while (i > 0)
  {
    size_t j = (size_t)((i - 1) / 2); // calcule de l'indice du parent
    if (bpq->array[i].key > bpq->array[j].key)
    {
      swap(&bpq->array[i], &bpq->array[j]);
    }
    i = j;
  }
  bpq->size++;
  return true;
}

void bpqReplaceMaximum(BoundedPriorityQueue *bpq, double key, size_t value)
{
  bpq->array[0].data = value;
  bpq->array[0].key = key;
  heapify(bpq->array, bpq->size, 0);
}

double bpqMaximumKey(const BoundedPriorityQueue *bpq)
{
  if (bpq->size > 0)
  {
    return bpq->array[0].key;
  }
  else
  {
    return 0;
  }
}

size_t *bpqGetItems(const BoundedPriorityQueue *bpq)
{
  if (bpq->size < 1)
  {
    return NULL;
  }

  size_t *values = (size_t *)malloc(bpq->size * sizeof(size_t));
  for (size_t i = 0; i < bpq->size; i++)
  {
    values[i] = bpq->array[i].data;
  }
  return values;
}

size_t bpqSize(const BoundedPriorityQueue *bpq)
{
  return bpq->size;
}

size_t bpqCapacity(const BoundedPriorityQueue *bpq)
{
  return bpq->Capacity;
}
/*************************************/
/* Fin fonction de queue a prioriter */
/*************************************/
