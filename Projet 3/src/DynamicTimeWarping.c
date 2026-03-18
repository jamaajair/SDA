#include "Sketch.h"
#include "DynamicTimeWarping.h"
#include <math.h>
#include <stdlib.h>

static double distanceBtw(Point a, Point b)
{
  return (abs(a.x - b.x) + abs(a.y - b.y)) / 2;
}

static double minimumBtw(double v1, double v2, double v3)
{
  double min = v1 < v2 ? v1 : v2;
  min = min < v3 ? min : v3;
  return min;
}

double dtw(Sketch sketch1, Sketch sketch2, double maxDistance)
{
  double matrice_distance[sketch1.size][sketch2.size];
  matrice_distance[0][0] = distanceBtw(sketch1.points[0], sketch2.points[0]);
  for (size_t i = 1; i < sketch1.size; i++)
  {
    matrice_distance[i][0] = matrice_distance[i - 1][0] + distanceBtw(sketch1.points[i], sketch2.points[0]);
  }

  for (size_t j = 1; j < sketch2.size; j++)
  {
    matrice_distance[0][j] = matrice_distance[0][j - 1] + distanceBtw(sketch1.points[0], sketch2.points[j]);
  }

  for (size_t i = 0; i < sketch1.size; i++)
  {
    double currMin = INFINITY;
    for (size_t j = 0; j < sketch2.size; j++)
    {
      if (!(i == 0 || j == 0))
      {
        matrice_distance[i][j] = distanceBtw(sketch1.points[i], sketch2.points[j]) +
                                 minimumBtw(matrice_distance[i - 1][j - 1], matrice_distance[i - 1][j], matrice_distance[i][j - 1]);
      }

      currMin = currMin < matrice_distance[i][j] ? currMin : matrice_distance[i][j];
    }
    if (currMin > maxDistance)
    {
      return INFINITY;
    }
  }
  return matrice_distance[sketch1.size - 1][sketch2.size - 1];
}