#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} Object;

typedef struct Request {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
} Request;

void func_00158B98(Request *);

void func_00159640(Object *arg0)
{
    Request request;
    Request *pointer;

    if (arg0 != NULL) {
        request.unknown_10 = arg0->unknown_0C;
        request.unknown_00 = arg0->unknown_00;
        request.unknown_04 = arg0->unknown_04;
        request.unknown_0C = arg0->unknown_08 + 1;
        request.unknown_14 = 0x19;
        request.unknown_08 = arg0->unknown_08;
        pointer = &request;
    } else
        pointer = NULL;
    func_00158B98(pointer);
}
