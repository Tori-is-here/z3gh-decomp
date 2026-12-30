#ifndef TYPES_H
#define TYPES_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long s64; /* 64 bits on this compiler */
typedef unsigned long u64;
typedef float f32;

void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);

#endif
