#ifndef DBZ_VECTOR4_H
#define DBZ_VECTOR4_H

/* The game's general four-float vector. It has to be a union with the array
 * first and two struct views after it: the compiler copies or initialises such
 * a union once as a quadword and then again float by float, and the original
 * does the same. */
typedef union Vector4 {
    f32 v[4];
    struct { f32 x; f32 y; f32 z; f32 w; } position;
    struct { f32 r; f32 g; f32 b; f32 a; } color;
} Vector4 __attribute__((aligned(16)));

#endif
