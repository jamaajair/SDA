/* ========================================================================= *
 * SelectByQuicksort
 * Implementation of the selection algorithm using quicksort
 * ========================================================================= */
#include <stddef.h>
#include <stdlib.h>
#include <assert.h>
#include "Select.h"

static void swap(int *a, int *b)
{
    assert(a != NULL && b != NULL);
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

static int partition(int *array, int greaterVal, int smallestVal)
{
    assert(array != NULL);
    /* pivot index randomly generate and place at last position of the array*/
    int pivotIndex = smallestVal + (rand() % (greaterVal - smallestVal));
    if (pivotIndex != greaterVal)
    {
        swap(&array[pivotIndex], &array[greaterVal]);
    }

    int pivot = array[greaterVal];
    int i = smallestVal - 1;
    for (int j = smallestVal; j < greaterVal; j++)
    {
        if (array[j] < pivot)
        {
            i++;
            swap(&array[i], &array[j]);
        }
    }
    swap(&array[i + 1], &array[greaterVal]);
    return (i + 1);
}

static void Qsort(int *array, int greaterVal, int smallestVal)
{
    assert(array != NULL);
    if (smallestVal < greaterVal)
    {
        int pivotIndex = partition(array, greaterVal, smallestVal);
        Qsort(array, pivotIndex - 1, smallestVal);
        Qsort(array, greaterVal, pivotIndex + 1);
    }
}

// attention il y aura peut etre un probleme avce la fonction select de stdlib.h

int select(int *array, size_t length, size_t k)
{
    assert(array != NULL);
    Qsort(array, length - 1, 0);
    return array[k];
}
