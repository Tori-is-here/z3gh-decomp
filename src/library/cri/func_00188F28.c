#include "common.h"

typedef struct Image {
    s32 data;
    s32 format;
    s32 width;
    s32 height;
} Image;

typedef struct Plane {
    s32 words[4];
} Plane;

typedef struct Layers {
    s32 data[3];
    s32 width[3];
} Layers;

typedef struct Object {
    s32 unknown_00;
    Plane planes[4];
    s32 unknown_44;
    s32 unknown_48;
} Object;

void func_00188FF0(Plane *, s32, s32, s32);
void func_00185340(s32, s32, s32, Layers *);

void func_00188F28(Image *arg0, Object *arg1)
{
    Layers layers;
    s32 height = arg0->height;
    s32 width = arg0->width;
    s32 format = arg0->format;

    arg1->unknown_44 = width;
    arg1->unknown_48 = height;
    if (format != 3) {
        func_00188FF0(&arg1->planes[0], arg0->data, width, height);
    } else {
        func_00185340(arg0->data, width, height, &layers);
        func_00188FF0(&arg1->planes[0], layers.data[0], layers.width[0], height);
        func_00188FF0(&arg1->planes[1], layers.data[1], layers.width[1], height);
        func_00188FF0(&arg1->planes[2], layers.data[2], layers.width[2], height);
    }
}
