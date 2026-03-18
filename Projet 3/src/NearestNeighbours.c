#include "NearestNeighbours.h"
#include "BoundedPriorityQueue.h"
#include "DynamicTimeWarping.h"
#include "math.h"
#include <stdlib.h>

SketchDistance *nearestNeighbours(const Dataset *dataset, Sketch query, size_t k)
{
  BoundedPriorityQueue *bpq = bpqCreate(k);
  double currDist = 0;
  for (size_t i = 0; i < k && i < dataset->size; i++)
  {
    currDist = dtw(query, dataset->sketches[i], INFINITY);
    bpqInsert(bpq, currDist, i);
  }
  for (size_t i = k; i < dataset->size; i++)
  {
    currDist = dtw(query, dataset->sketches[i], bpqMaximumKey(bpq));
    if (bpqMaximumKey(bpq) > currDist)
    {
      bpqReplaceMaximum(bpq, currDist, i);
    }
  }

  size_t *sketIndice = bpqGetItems(bpq);
  size_t size = k < dataset->size ? k : dataset->size;
  SketchDistance *nearestSketch = malloc(size * sizeof(SketchDistance));
  if (!nearestSketch)
  {
    return NULL;
  }

  for (size_t i = 0; i < k; i++)
  {
    nearestSketch[i].sketch = &(dataset->sketches[sketIndice[i]]);
    nearestSketch[i].distance = dtw(query, *nearestSketch[i].sketch, INFINITY);
  }
  bpqFree(bpq);
  free(sketIndice);
  return nearestSketch;
}