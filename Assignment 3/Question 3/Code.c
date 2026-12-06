/* Programmer: Abdul Hayee Kamboh 
Program: Polymorphic Geometry Engine Using (VOID* AND STRUCTS)
Roll No: 26K-0026
Section: BSAI-1A */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

enum { DOT = 0, LINE = 1, TRIANGLE = 2, SQUARE = 3, RECTANGLE = 4 }; // Types 
enum { AREA = 0, PERIMETER = 1, DISTANCE = 2 }; // Properties 

typedef struct { int type; float x, y; } Dot;
typedef struct { int type; float x1, y1, x2, y2; } Line;
typedef struct { int type; float x1, y1, x2, y2, x3, y3; } Triangle;
typedef struct { int type; float x, y, side; } Square;
typedef struct { int type; float x, y, width, height; } Rectangle;

static float dist(float x1, float y1, float x2, float y2) {
    return sqrtf((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

static float fromOrigin(float x, float y) { return dist(0, 0, x, y); } // Distance of a point from the origin 

float calculateProperty(void *shapePtr, int propertyType) 
{
    switch (*(int *)shapePtr) 
    {
    case DOT:
      {
        Dot *d = (Dot *)shapePtr;
        if (propertyType == DISTANCE) return fromOrigin(d->x, d->y);
        return 0.0f; // area or perimeter
    }
    case LINE: {
        Line *l = (Line *)shapePtr;
        if (propertyType == PERIMETER) return dist(l->x1, l->y1, l->x2, l->y2);
        if (propertyType == DISTANCE) // Midpoint
            return fromOrigin((l->x1 + l->x2) / 2, (l->y1 + l->y2) / 2);
        return 0.0f;
    }
    case TRIANGLE: {
        Triangle *t = (Triangle *)shapePtr;
        if (propertyType == AREA)
            return fabsf(t->x1 * (t->y2 - t->y3) + t->x2 * (t->y3 - t->y1) +
                         t->x3 * (t->y1 - t->y2)) / 2.0f;
        if (propertyType == PERIMETER)
            return dist(t->x1, t->y1, t->x2, t->y2) +
                   dist(t->x2, t->y2, t->x3, t->y3) +
                   dist(t->x3, t->y3, t->x1, t->y1);
    
        return fromOrigin((t->x1 + t->x2 + t->x3) / 3, (t->y1 + t->y2 + t->y3) / 3);
    }
    case SQUARE: {
        Square *s = (Square *)shapePtr;
        if (propertyType == AREA) return s->side * s->side;
        if (propertyType == PERIMETER) return 4 * s->side;
    
        return fromOrigin(s->x + s->side / 2, s->y + s->side / 2);
    }
    case RECTANGLE: {
        Rectangle *r = (Rectangle *)shapePtr;
        if (propertyType == AREA) return r->width * r->height;
        if (propertyType == PERIMETER) return 2 * (r->width + r->height);

        return fromOrigin(r->x + r->width / 2, r->y + r->height / 2);
    }
    default:
        return -1.0f;
    }
}

int main(void) 
{
    int COUNT = 5;
    const char *names[] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};
    void *shapes[5];

    Dot *d = (Dot *)malloc(sizeof(Dot));
    Line *l = (Line *)malloc(sizeof(Line));
    Triangle *t = (Triangle *)malloc(sizeof(Triangle));
    Square *s = (Square *)malloc(sizeof(Square));
    Rectangle *r = (Rectangle *)malloc(sizeof(Rectangle));
    if (!d || !l || !t || !s || !r) {
        fprintf(stderr, "Error: out of memory\n");
        return 1;
    }

    d->type = DOT; d->x = 3; d->y = 4;
    l->type = LINE; l->x1 = 0; l->y1 = 0; l->x2 = 3; l->y2 = 4;
    t->type = TRIANGLE; t->x1 = 0; t->y1 = 0; t->x2 = 4; t->y2 = 0; t->x3 = 0; t->y3 = 3;
    s->type = SQUARE; s->x = 1; s->y = 1; s->side = 2;
    r->type = RECTANGLE; r->x = 0; r->y = 0; r->width = 4; r->height = 6;

    shapes[0] = d; shapes[1] = l; shapes[2] = t; shapes[3] = s; shapes[4] = r;

    for (int i = 0; i < COUNT; i++) {
        printf("%-10s Area: %8.3f  Perimeter/Length: %8.3f  DistFromOrigin: %8.3f\n",
               names[i],
               calculateProperty(shapes[i], AREA),
               calculateProperty(shapes[i], PERIMETER),
               calculateProperty(shapes[i], DISTANCE));
    }
    for (int i = 0; i < COUNT; i++) free(shapes[i]);
    return 0;
}
