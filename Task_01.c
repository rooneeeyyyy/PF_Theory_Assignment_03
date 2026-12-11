#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef struct Dot{
    int type;
    float x;
    float y;
}Dot;

typedef struct Line{
    int type;
    float x1;
    float x2;
    float y1;
    float y2;
}Line;

typedef struct Triangle{
    int type;
    float x1;
    float x2;
    float x3;
    float y1;
    float y2;
    float y3;
}Triangle;

typedef struct Square{
    int type;
    float x;
    float y;
    float length;
}Square;

typedef struct Rectangle{
    int type;
    float x;
    float y;
    float width;
    float height;
}Rectangle;


float calculateProperty(void* shapePtr, int propertyType){
    int type = *(int*)shapePtr;
    float area = 0;
    float perimeter = 0;
    float distance = 0;
    switch (type)
    {
    case (0):{
        Dot *d = (Dot*)shapePtr;
        area = 0;
        perimeter = 0;
        distance = (sqrt((d->x * d->x) + (d->y * d->y)));
    }
        break;

    case (1):{
        Line * l = (Line*)shapePtr;
        area = 0;
        float x = (l->x2 - l->x1);
        float y = (l->y2 - l->y1);
        perimeter = sqrt((x*x)+ (y*y));
        distance = sqrt((l->x1*l->x1)+ (l->y1*l->y1));
    }
        break;
    case (2):{
        Triangle *t = (Triangle*)shapePtr;
        float s;
        s = (t->x1*(t->y2 - t->y3)) + (t->x2*(t->y3 - t->y1)) + (t->x3 * (t->y1 - t->y2));
        area = 0.5*fabs(s);
        float x,y,z, s1, s2, s3;
        x = (t->x2 - t->x1);
        y = (t->y2 - t->y1);
        s1 = sqrt((x*x)+(y*y));
        x = (t->x3 - t->x2);
        y = (t->y3 - t->y2);
        s2 = sqrt((x*x)+(y*y));
        x = (t->x3 - t->x1);
        y = (t->y3 - t->y1);
        s3 = sqrt((x*x)+(y*y));
        perimeter = s1 + s2 + s3;
        distance = sqrt((t->x1*t->x1)+ (t->y1*t->y1));
    }
        break;
    case (3):{
        Square *s = (Square*)shapePtr;
        area = s->length * s->length;
        perimeter = 4* s->length;
        distance = sqrt((s->x*s->x)+ (s->y*s->y)); 
    }
        break;
    case (4):{
        Rectangle *r = (Rectangle*)shapePtr;
        area = r->height * r->width;
        perimeter = 2*(r->height + r->width);
        distance = sqrt((r->x*r->x)+ (r->y*r->y));
    }
        break;
    default:
        printf("Invalid Choice\n");
        break;
    }
    switch (propertyType)
    {
    case (0):
        return area;
    case (1):
        return perimeter;
    case (2):
        return distance;
    
    default:
        printf("Invalid Operator\n");
    }
}
int main() {
    void *shapes[5];

    Dot *d = malloc(sizeof(Dot));
    d->type = 0;
    d->x = 3;
    d->y = 4;
    shapes[0] = d;

    Line *l = malloc(sizeof(Line));
    l->type = 1;
    l->x1 = 0;
    l->y1 = 0;
    l->x2 = 3;
    l->y2 = 4;
    shapes[1] = l;

    Triangle *t = malloc(sizeof(Triangle));
    t->type = 2;
    t->x1 = 0;
    t->y1 = 0;
    t->x2 = 4;
    t->y2 = 0;
    t->x3 = 0;
    t->y3 = 3;
    shapes[2] = t;

    Square *s = malloc(sizeof(Square));
    s->type = 3;
    s->x = 2;
    s->y = 2;
    s->length = 5;
    shapes[3] = s;

    Rectangle *r = malloc(sizeof(Rectangle));
    r->type = 4;
    r->x = 1;
    r->y = 1;
    r->width = 6;
    r->height = 3;
    shapes[4] = r;

    for(int i = 0; i < 5; i++) {
        printf("\nShape %d\n", i);
        printf("Area: %.2f\n", calculateProperty(shapes[i], 0));
        printf("Perimeter: %.2f\n", calculateProperty(shapes[i], 1));
        printf("Distance: %.2f\n", calculateProperty(shapes[i], 2));
    }

    for(int i = 0; i < 5; i++) {
        free(shapes[i]);
    }

    return 0;
}