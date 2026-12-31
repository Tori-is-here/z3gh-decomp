#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0x650];
    f32 points[0xD0][4];
    s32 side;
} Actor;

typedef struct Request {
    void *source, *camera, *start, *end;
    Actor *actor;
    s32 unknown_14, start_point, end_point;
    u8 unknown_20[8];
    s16 kind, index, flags;
} Request;

typedef struct Track {
    u8 unknown_00[0x20];
    void *source, *camera, *start, *end;
    f32 delay;
    u8 unknown_34[0x34];
    s32 start_point, end_point;
    u8 unknown_70[0x40];
} Track;

typedef struct File {
    u8 magic[4];
    s32 unknown_04, count, offset;
} File;

typedef struct RenderData {
    u8 unknown_0000[0x60];
    f32 origin[4];
    u8 unknown_0070[0x1F4];
    void *camera_position;
} RenderData;

extern RenderData *D_00428160;
extern File *D_00571848[];
extern const char D_00426728[];
extern File *func_0020D630(s32 side, s32 kind, s32 index);
extern s32 strncmp_001287D8(const void *, const void *, u32);
extern void func_002D2260(Track *track, Request *request);

/* Static in the original: process_atr_track_records relies on the registers that it leaves alone. */
static void configure_atr_track_pointer_words(Track *track, Request *request)
{
    Actor *actor = request->actor;

    if (request->source != NULL)
        track->source = request->source;
    else
        track->source = D_00428160->origin;
    if (request->camera != NULL)
        track->camera = request->camera;
    else
        track->camera = D_00428160->camera_position;
    if (request->start != NULL)
        track->start = request->start;
    else if (request->flags & 0x8000)
        track->start = actor->points[request->start_point];
    else
        track->start = actor->points[track->start_point];
    if (request->end != NULL)
        track->end = request->end;
    else if (request->flags & 0x8000)
        track->end = actor->points[request->end_point];
    else
        track->end = actor->points[track->end_point];
}

void process_atr_track_records(Request *request)
{
    File *file;
    Track *tracks;
    s32 i;
    s32 count = 0;

    if (request->flags & 0x2000)
        file = D_00571848[request->index];
    else
        file = func_0020D630(request->actor->side, request->kind, request->index);
    if (strncmp_001287D8(file, D_00426728, 4) == 0) {
        count = file->count;
        tracks = (Track *)((u8 *)file + file->offset);
    }
    for (i = 0; i < count; i++) {
        tracks = &tracks[i];
        configure_atr_track_pointer_words(tracks, request);
        if (!(tracks->delay <= 0.0f))
            func_002D2260(tracks, request);
    }
}
