/* ========================================================================= *
 * QuickSelect
 * Implementation of the QuickSelect algorithm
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

static int partition(int *array, int greaterVal, int smallestVal, int pivotIndex)
{
    assert(array != NULL);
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

static int Qselect(int *array, int greaterVal, int smallestVal, int k)
{
    assert(array != NULL);

    if (smallestVal == greaterVal)
    {
        return array[smallestVal];
    }
    int pivotIndex = smallestVal + (rand() % (greaterVal - smallestVal));
    pivotIndex = partition(array, greaterVal, smallestVal, pivotIndex);

    // the pivot is the element search
    if (k == pivotIndex)
    {
        return array[k];
    }

    // the element search is on the left side
    if (k < pivotIndex)
    {
        return Qselect(array, pivotIndex - 1, smallestVal, k);
    }

    // the element search is on the right side
    if (k > pivotIndex)
    {
        return Qselect(array, greaterVal, pivotIndex + 1, k);
    }
    return 0; // ce cas ne sera jamais, juste pour éviter le warning du compilateur vu que le module est une fonction
}

// attention il y aura peut etre un probleme avce la fonction select de stdlib.h
int select(int *array, size_t length, size_t k)
{
    assert(array != NULL);
    return Qselect(array, length - 1, 0, k);
}
