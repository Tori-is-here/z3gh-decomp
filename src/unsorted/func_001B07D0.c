#include "m2c_prelude.h"

typedef struct Request {
    u8 unknown_00[0x20];
    s32 unknown_20;
    s32 unknown_24;
    u8 unknown_28[8];
    s32 unknown_30;
    u8 unknown_34[0x1C];
} Request;

typedef struct Message {
    s32 value;
    s32 unknown_04[3];
} Message;

typedef struct RenderData {
    u8 unknown_0000[0x7E6];
    s16 fade_mode;
    u8 unknown_07E8[0x8150];
    s32 state;
    u8 unknown_893C[0x10];
    s32 unknown_894C;
    s32 unknown_8950;
    u8 unknown_8954[0x19A];
    s8 unknown_8AEE;
    s8 unknown_8AEF;
    u8 unknown_8AF0[7];
    s8 audio_variant;
} RenderData;

extern RenderData *g_render_data_base;
extern void dispatch_character_audio_fade_mode(s32);
extern void dispatch_character_operation_callback(s32, s32);
extern void func_001AA3A0(s32, Request *);
extern void func_0022AA80(s32, Message *);
extern void *memset(void *, s32, u32);
extern s32 select_character_audio_variant_and_request(s32, s32);

/* Starts the end of a round: sends the events and asks for the sounds that go with it. */
void func_001B07D0(void)
{
    RenderData *render = g_render_data_base;
    s32 state = render->state;
    Request request;
    Message message;
    render->state = 3;
    render->unknown_894C = 0;
    render->unknown_8950 = 0;
    render->unknown_8AEE = 1;
    render->unknown_8AEF = 1;
    memset(&request, 0, sizeof(request));
    request.unknown_30 = 1;
    request.unknown_20 = 0;
    request.unknown_24 = 0;
    func_001AA3A0(1, &request);
    if (state != 0)
        dispatch_character_operation_callback(2, 0);
    message.value = 1;
    func_0022AA80(0x27, &message);
    func_0022AA80(0x13, NULL);
    dispatch_character_audio_fade_mode(render->fade_mode);
    render->audio_variant = select_character_audio_variant_and_request(0, -1);
}
