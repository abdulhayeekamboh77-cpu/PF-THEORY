/* Programmer: Abdul Hayee Kamboh 
Program: Geometric Convex hull Engine
Roll No: 26K-0026
Section: BSAI-1A */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define AREA 1
#define PERIMETER 2
#define DISTANCE 3

typedef struct
{
    int type;   // 0 for Dot
    double x;
    double y;
} Dot;

typedef struct
{
    int type;   // 1 for Line
    double x1, y1;
    double x2, y2;
} Line;

double calculateProperty(void *shapePtr, int propertyType) // Polymorphic function
{
    int type = *(int *)shapePtr;

    if (type == 0)
    {
        Dot *d = (Dot *)shapePtr;
        if (propertyType == DISTANCE)
            return sqrt(d->x * d->x + d->y * d->y);
        return 0;
    }
    if (type == 1)
    {
        Line *l = (Line *)shapePtr;
        double dx = l->x2 - l->x1;
        double dy = l->y2 - l->y1;
        if (propertyType == PERIMETER)
            return sqrt(dx * dx + dy * dy);
        if (propertyType == DISTANCE)
        {
            double mx = (l->x1 + l->x2) / 2;
            double my = (l->y1 + l->y2) / 2;
            return sqrt(mx * mx + my * my);
        }
        return 0;
    }
    return -1;
}

double cross(Dot o, Dot a, Dot b) // Cross Product of Vectors
{
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

int compareDots(const void *p, const void *q)
{
    const Dot *a = (const Dot *)p;
    const Dot *b = (const Dot *)q;

    if (a->x < b->x) return -1;
    if (a->x > b->x) return 1;
    if (a->y < b->y) return -1;
    if (a->y > b->y) return 1;
    return 0;
}

Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount)
{
    Dot *sorted = (Dot *)malloc(n * sizeof(Dot));
    for (int i = 0; i < n; i++)
        sorted[i] = points[i];
    qsort(sorted, n, sizeof(Dot), compareDots);

    Dot *hull = (Dot *)malloc(2 * n * sizeof(Dot));
    int k = 0;
  
    for (int i = 0; i < n; i++)
    {
        while (k >= 2 && cross(hull[k - 2], hull[k - 1], sorted[i]) <= 0)
            k--;
        hull[k++] = sorted[i];
    }

    for (int i = n - 2, t = k + 1; i >= 0; i--)
    {
        while (k >= t && cross(hull[k - 2], hull[k - 1], sorted[i]) <= 0)
            k--;
        hull[k++] = sorted[i];
    }

    int m = k - 1;
    Line *edges = (Line *)malloc(m * sizeof(Line));

    for (int i = 0; i < m; i++)
    {
        edges[i].type = 1;
        edges[i].x1 = hull[i].x;
        edges[i].y1 = hull[i].y;
        edges[i].x2 = hull[i + 1].x;
        edges[i].y2 = hull[i + 1].y;
    }

    *hullEdgeCount = m;
    free(sorted);
    free(hull);
    return edges;
}

int main()
{
    FILE *fp = fopen("points.txt", "r");
    if (fp == NULL)
    {
        printf("Error: cannot open points.txt\n");
        return 1;
    }

    int n;
    fscanf(fp, "%d", &n);
    Dot *points = (Dot *)malloc(n * sizeof(Dot));
    for (int i = 0; i < n; i++)
    {
        points[i].type = 0;
        fscanf(fp, "%lf,%lf", &points[i].x, &points[i].y);
    }
    fclose(fp);

    int edgeCount = 0;
    Line *hull = computeConvexHull(points, n, &edgeCount);

    printf("Convex hull has %d edges:\n", edgeCount);

    double perimeter = 0;
    for (int i = 0; i < edgeCount; i++)
    {
        double len = calculateProperty(&hull[i], PERIMETER);
        perimeter += len;
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f)  length = %.4f\n", i + 1,
               hull[i].x1, hull[i].y1, hull[i].x2, hull[i].y2, len);
    }
    printf("Total perimeter = %.4f\n", perimeter);

    free(points);
    free(hull);
    return 0;
}
