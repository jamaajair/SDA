/* ========================================================================= *
 * MedianOfMedians
 * Implementation of the median of medians selection algorithm
 * ========================================================================= */

#include <stddef.h>
#include <assert.h>
#include "Select.h"

static void insertSort(int *array, int size)
{
    assert(array != NULL && size > 0);
    int j;
    for (int i = 1; i <= size; i++)
    {
        int currElement = array[i];
        for (j = i; j > 0 && array[j - 1] > currElement; j--)
        {
            array[j] = array[j - 1];
        }
        array[j] = currElement;
    }
}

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

static int medianOfMedians(int *array, int greaterVal, int smallestVal, int k, int count)
{
    assert(array != NULL);
    if (smallestVal == greaterVal)
    {
        return array[smallestVal];
    }
    if (count < 4)
    {
        insertSort(array + smallestVal, count);
        if (array[smallestVal] != array[(int)(count / 2) + smallestVal])
        {
            swap(&array[smallestVal], &array[(int)(count / 2) + smallestVal]);
        }
    }
    else
    {
        int nbSubMedian = (((int)count % 5) == 0 ? (int)count / 5 : (int)count / 5 + 1);
        for (int i = 0; i < (int)(count / 5); i++)
        {
            insertSort(array + (5 * i) + smallestVal, 4);
            swap(&array[(5 * i) + 2 + smallestVal], &array[i + smallestVal]);
        }
        if (count % 5 != 0)
        {
            insertSort(array + (count - (count % 5) + smallestVal), (int)count % 5);
            swap(&array[count / 5 + smallestVal], &array[count - (int)((count % 5) / 2) + smallestVal]);
        }
        return medianOfMedians(array, greaterVal, smallestVal, k, nbSubMedian);
    }

    int pivotIndex = smallestVal;
    pivotIndex = partition(array, greaterVal, smallestVal, pivotIndex);

    // the pivot is the element search
    if (k == pivotIndex)
    {
        return array[k];
    }

    // the element search is on the left side
    if (k < pivotIndex)
    {
        return medianOfMedians(array, pivotIndex - 1, smallestVal, k, (pivotIndex - 1) - smallestVal);
    }

    // the element search is on the right side
    if (k > pivotIndex)
    {
        return medianOfMedians(array, greaterVal, pivotIndex + 1, k, greaterVal - (pivotIndex + 1));
    }
    return 0; // eviter les warnign de compilation ce cas ne sera jamais 
}

int select(int *array, size_t length, size_t k)
{
    assert(array != NULL && length > 0 && k >= 0);
    return medianOfMedians(array, length - 1, 0, k, length - 1);
}
