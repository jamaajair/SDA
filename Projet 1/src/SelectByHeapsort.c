/* ========================================================================= *
 * SelectByHeapsort
 * Implementation of the selection algorithm using heapsort
 * ========================================================================= */
#include <stddef.h>
#include <assert.h>

#include "Select.h"

static void swap(int *a, int *b)
{
  assert(a != NULL && b != NULL);
  int tmp = *a;
  *a = *b;
  *b = tmp;
}

static void heapify(int arr[], size_t length, size_t i)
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

static void heapsort(int arr[], size_t length)
{

  for (int i = (length / 2); i >= 0; i--)
    heapify(arr, length, i);

  for (int i = (length - 1); i >= 0; i--)
  {
    swap(&arr[0], &arr[i]);
    heapify(arr, i, 0);
  }
}

int select(int *array, size_t length, size_t k)
{
  heapsort(array, length);
  return array[k];
}
