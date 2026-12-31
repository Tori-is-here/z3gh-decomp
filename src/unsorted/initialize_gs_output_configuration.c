#include "m2c_prelude.h"

typedef struct DisplaySettings {
    s8 output_mode, buffering, interlace, format, depth_format, unknown_05;
    s16 width, height, render_width, render_height;
    s16 order_count;
    s32 unknown_10;
    s16 unknown_14, unknown_16;
    s32 unknown_18, unknown_1C;
    s8 unknown_20, unknown_21;
    s8 output_interlace, field_mode, output_format;
    s16 output_width, output_height;
} DisplaySettings;

typedef struct RenderParams {
    s8 interlace, format, depth_format, unknown_05;
    s16 width, height, render_width, render_height;
    s32 back_page, depth_page;
} RenderParams;

typedef union ModeRegister {
    u64 value;

    struct {
        u64 interlace : 1;
        u64 frame_mode : 1;
        u64 rest : 62;
    } f;
} ModeRegister;

typedef union DisplayBufferRegister {
    u64 value;

    struct {
        u64 page : 9;
        u64 row_width : 6;
        u64 format : 5;
        u64 rest : 44;
    } f;
} DisplayBufferRegister;

typedef union DisplayRegister {
    u64 value;

    struct {
        u64 x : 12;
        u64 y : 11;
        u64 scale_x : 4;
        u64 scale_y : 2;
        u64 unused : 3;
        u32 width : 12;
        u32 height : 11;
        u32 rest : 9;
    } f;
} DisplayRegister;

typedef struct DisplayEnvironment {
    s64 mode;
    ModeRegister sync;
    DisplayBufferRegister buffer;
    DisplayRegister display;
    u64 background;
} DisplayEnvironment;

typedef union FrameRegister {
    u64 value;

    struct {
        u64 page : 9;
        u64 unused_9 : 7;
        u64 row_width : 6;
        u64 unused_22 : 2;
        u64 format : 6;
        u64 unused_30 : 2;
        u64 mask : 32;
    } f;
} FrameRegister;

typedef union OffsetRegister {
    u64 value;

    struct {
        u64 x : 16;
        u64 unused_16 : 16;
        u64 y : 16;
        u64 unused_48 : 16;
    } f;
} OffsetRegister;

typedef union ScissorRegister {
    u64 value;

    struct {
        u64 left : 11;
        u64 unused_11 : 5;
        u64 right : 11;
        u64 unused_27 : 5;
        u64 top : 11;
        u64 unused_43 : 5;
        u64 bottom : 11;
        u64 unused_59 : 5;
    } f;
} ScissorRegister;

typedef union DitherRegister {
    u64 value;

    struct {
        u64 enabled : 1;
        u64 rest : 63;
    } f;
} DitherRegister;

typedef struct DrawEnvironment {
    FrameRegister frame;
    u64 frame_address;
    FrameRegister zbuf;
    u64 zbuf_address;
    OffsetRegister offset;
    u64 offset_address;
    ScissorRegister scissor;
    u64 scissor_address;
    u64 mode, mode_address;
    u64 clamp, clamp_address;
    DitherRegister dither;
    u64 dither_address;
    u64 test, test_address;
} DrawEnvironment;

typedef struct Color {
    s32 value;
    f32 q;
} Color;

typedef union Vertex {
    u64 value;

    struct {
        u64 x : 16;
        u64 y : 16;
        u64 z : 32;
    } f;
} Vertex;

typedef struct ClearEnvironment {
    u64 test_before, test_before_address;
    u64 primitive, primitive_address;
    Color color;
    u64 color_address;
    Vertex first;
    u64 first_address;
    Vertex second;
    u64 second_address;
    u64 test_after, test_after_address;
} ClearEnvironment;

typedef struct DisplayBuffers {
    DisplayEnvironment display[2];
    u64 first_tag[2];
    DrawEnvironment first_draw, first_field_draw;
    ClearEnvironment first_clear;
    u64 second_tag[2];
    DrawEnvironment second_draw, second_field_draw;
    ClearEnvironment second_clear;
} DisplayBuffers;

typedef struct ClearArea {
    u32 frame;
    u8 unknown_04[0xC];
    u32 width, height;
    u8 unknown_18[8];
    u32 first;
    u8 unknown_24[0xC];
    u32 second;
    u8 unknown_34[0xC];
} ClearArea;

typedef struct ClearPacket {
    u8 unknown_00[0x50];
    ClearArea output, render;
} ClearPacket;

typedef struct CopyTag {
    u16 loops;
    u8 unknown_02[0xE];
    u16 count;
} CopyTag;

typedef struct CopyPacket {
    u32 frame;
    u8 unknown_04[0xC];
    u32 zbuf;
    u8 unknown_14[0xE];
    u16 right;
    u8 unknown_24[2];
    u16 bottom;
    u8 unknown_28[8];
    u32 left, top;
    u8 unknown_38[0x28];
    u32 texture;
    u8 unknown_64[0x2C];
    u32 texture_right, texture_bottom;
    u8 unknown_98[8];
    s32 has_dither;
} CopyPacket;

extern RenderParams D_00436870;
extern u8 D_00436540[], D_00412660[], D_00412680[], D_00412EB0[], D_00412ED0[];
extern s32 D_00427910, D_00427974, D_00427EB0, D_0042802C, D_00428030, D_00428044, D_00428070;
extern void *D_00427EB4;
extern s8 D_00427970, D_00428074, D_00428078, D_0042807C, D_00428080, D_00428088;
extern s8 D_004280CC, D_004280D0, D_004280D4, D_004280D8, D_004280DC;
extern f32 D_00427978, D_0042803C, D_00428040;
extern u32 D_00428094, D_00428098, D_0042809C, D_004280A0, D_004280A4, D_004280A8;
extern u32 D_004280F4, D_004280F8, D_004280FC, D_00428100, D_00428104, D_00428108, D_00428110, D_00428114;
extern void *calloc_001248A0(u32, u32);
extern void func_00131750(RenderParams *);
extern void func_00100250(s16, s16, s16, s16);
extern void func_001003F0(void);
extern void FlushCache_0010A4E0(s32);
extern void func_00101520(DisplayBuffers *, s16, s16, s16, s16, s16, s16);
extern void sceGsSetHalfOffset_00101230(DrawEnvironment *, s16, s16, s16);
extern void set_centered_gs_xyoffset(DrawEnvironment *, s16, s16, s16);
extern s32 wait_or_read_vif1_gif_busy_flags(s32, s32);
extern void func_00146770(s32, s32, s32, s32, s32, s32, s32);
extern void rebuild_gs_overlay_packet_layout(void);
extern void func_00148930(void);
extern void adjust_gs_display_origin(s32, s32);

void initialize_gs_output_configuration(DisplaySettings *settings)
{
    u32 size;
    DisplayBuffers *buffers;
    u8 *packet;

    D_00436870.interlace = settings->interlace;
    D_00436870.format = settings->format;
    D_00436870.depth_format = settings->depth_format;
    D_00436870.unknown_05 = settings->unknown_05;
    D_00436870.width = settings->width;
    D_00436870.height = settings->height;
    D_00436870.render_width = settings->render_width;
    D_00436870.render_height = settings->render_height;
    if (D_00427910 == -1 && settings->order_count > 0) {
        D_00427910 = settings->order_count;
        D_00427EB0 = 0;
        D_00427EB4 = calloc_001248A0(0x40, settings->order_count * 8);
    }
    func_00131750(NULL);
    D_00428074 = settings->output_mode;
    D_00428088 = settings->buffering;
    if (D_00428088 == 1) {
        settings->output_format = settings->format;
        settings->output_width = D_00428094;
        settings->output_height = D_00428098;
        if (settings->output_mode == 2 || settings->output_mode == 3) {
            if (settings->height >= 0x1C0)
                settings->output_interlace = 1;
            else
                settings->output_interlace = settings->interlace;
            settings->field_mode = (!settings->interlace && settings->height >= 0x1C0) ? 0 : 1;
        } else {
            settings->output_interlace = 0;
            settings->field_mode = 0;
        }
    }
    D_0042807C = settings->output_interlace;
    D_00428080 = settings->field_mode;
    D_0042809C = settings->output_width;
    D_004280A0 = (settings->output_interlace && settings->field_mode) ? 2.0f * settings->output_height
                                                                      : settings->output_height;
    D_004280A4 = (settings->output_width + 0x3F) & ~0x3F;
    D_004280A8 = settings->output_height;
    D_00428104 = 0;
    D_00428108 = 0;
    D_004280D4 = settings->output_format;
    D_004280FC = D_004280A4 * D_004280A8;
    D_00428100 = D_004280FC;
    switch (D_004280D4) {
    case 0:
    case 1:
        D_004280D8 = 4;
        D_00428100 *= 4;
        size = (D_004280A8 + 0x1F) & ~0x1F;
        break;
    case 2:
    case 10:
        D_004280D8 = 2;
        D_00428100 *= 2;
        size = (D_004280A8 + 0x3F) & ~0x3F;
        break;
    }
    size = D_004280D8 * (D_004280A4 * size);
    D_004280F8 = (D_004280F4 = (((size >> 2) + 0x7FF) >> 11) + D_00428104) << 13;
    D_00436870.back_page = D_004280F4;
    switch (D_004280CC) {
    case 0:
    case 1:
        size = (D_00428098 + 0x1F) & ~0x1F;
        break;
    case 2:
    case 10:
        size = (D_00428098 + 0x3F) & ~0x3F;
        break;
    }
    size = D_004280D0 * (((D_00428094 + 0x3F) & ~0x3F) * size);
    D_00428114 = (D_00428110 = (((size >> 2) + 0x7FF) >> 11) + D_004280F4) << 13;
    D_00436870.depth_page = D_00428110;
    func_00100250(0, D_0042807C, D_00428074, settings->field_mode ? 1 : 0);
    func_001003F0();
    if (D_00428074 != 3)
        D_00428044 = 60;
    else
        D_00428044 = 50;
    FlushCache_0010A4E0(0);
    buffers = (DisplayBuffers *)((u32)D_00436540 | 0x20000000);
    func_00101520(buffers, D_004280D4, D_004280A4, D_004280A8, 2, D_004280DC, 1);
    buffers->first_clear.color.value = D_00427974;
    if (D_00427970) {
        buffers->first_clear.first_address = 5;
        buffers->first_clear.second_address = 5;
    } else {
        buffers->first_clear.first_address = 13;
        buffers->first_clear.second_address = 13;
    }
    buffers->second_clear.test_before = buffers->first_clear.test_before;
    buffers->second_clear.test_before_address = buffers->first_clear.test_before_address;
    buffers->second_clear.primitive = buffers->first_clear.primitive;
    buffers->second_clear.primitive_address = buffers->first_clear.primitive_address;
    buffers->second_clear.color = buffers->first_clear.color;
    buffers->second_clear.color_address = buffers->first_clear.color_address;
    buffers->second_clear.first = buffers->first_clear.first;
    buffers->second_clear.first_address = buffers->first_clear.first_address;
    buffers->second_clear.second = buffers->first_clear.second;
    buffers->second_clear.second_address = buffers->first_clear.second_address;
    buffers->second_clear.test_after = buffers->first_clear.test_after;
    buffers->second_clear.test_after_address = buffers->first_clear.test_after_address;
    switch (D_00428074) {
    case 2:
    case 3:
    case 0x50:
        break;
    default:
        buffers->display[0].display.f.width = 0x4FF;
        buffers->display[1].display.f.width = 0x4FF;
        buffers->display[0].display.f.scale_x = 1;
        buffers->display[1].display.f.scale_x = 1;
        break;
    }
    buffers->display[0].display.f.height = D_004280A0 - 1;
    buffers->display[1].display.f.height = D_004280A0 - 1;
    buffers->display[0].buffer.f.page = 0;
    if (D_00428088 == 0)
        buffers->display[1].buffer.f.page = 0;
    else
        buffers->display[1].buffer.f.page = D_004280F4;
    buffers->display[0].sync.f.interlace = D_0042807C;
    buffers->display[0].sync.f.frame_mode = settings->field_mode;
    buffers->display[1].sync.f.interlace = D_0042807C;
    buffers->display[1].sync.f.frame_mode = settings->field_mode;
    {
        s64 mode = (s32)(((s32)(255.0f * D_00427978) << 8) | 0xA1);

        buffers->display[0].mode = mode;
        buffers->display[1].mode = mode;
    }
    {
        s32 dither = (D_004280CC & 2) ? 1 : 0;

        buffers->first_draw.frame.f.page = D_004280F4;
        buffers->first_draw.frame.f.row_width = (D_00428094 + 0x3F) >> 6;
        buffers->first_draw.frame.f.format = D_004280CC;
        buffers->first_draw.zbuf.f.page = D_00428110;
        buffers->first_draw.offset.f.x = (0x800 - (D_00428094 >> 1)) << 4;
        buffers->first_draw.offset.f.y = (0x800 - (D_00428098 >> 1)) << 4;
        buffers->first_draw.scissor.f.right = D_00428094 - 1;
        buffers->first_draw.scissor.f.bottom = D_00428098 - 1;
        buffers->first_draw.dither.f.enabled = dither;
        buffers->first_field_draw.frame.f.page = D_004280F4;
        buffers->first_field_draw.frame.f.row_width = (D_00428094 + 0x3F) >> 6;
        buffers->first_field_draw.frame.f.format = D_004280CC;
        buffers->first_field_draw.zbuf.f.page = D_00428110;
        buffers->first_field_draw.offset.f.x = (0x800 - (D_00428094 >> 1)) << 4;
        buffers->first_field_draw.offset.f.y = (0x800 - (D_00428098 >> 1)) << 4;
        buffers->first_field_draw.scissor.f.right = D_00428094 - 1;
        buffers->first_field_draw.scissor.f.bottom = D_00428098 - 1;
        buffers->first_field_draw.dither.f.enabled = dither;
    }
    buffers->second_draw.frame = buffers->first_draw.frame;
    buffers->second_draw.frame_address = buffers->first_draw.frame_address;
    buffers->second_draw.zbuf = buffers->first_draw.zbuf;
    buffers->second_draw.zbuf_address = buffers->first_draw.zbuf_address;
    buffers->second_draw.offset = buffers->first_draw.offset;
    buffers->second_draw.offset_address = buffers->first_draw.offset_address;
    buffers->second_draw.scissor = buffers->first_draw.scissor;
    buffers->second_draw.scissor_address = buffers->first_draw.scissor_address;
    buffers->second_draw.mode = buffers->first_draw.mode;
    buffers->second_draw.mode_address = buffers->first_draw.mode_address;
    buffers->second_draw.clamp = buffers->first_draw.clamp;
    buffers->second_draw.clamp_address = buffers->first_draw.clamp_address;
    buffers->second_draw.dither = buffers->first_draw.dither;
    buffers->second_draw.dither_address = buffers->first_draw.dither_address;
    buffers->second_draw.test = buffers->first_draw.test;
    buffers->second_draw.test_address = buffers->first_draw.test_address;
    buffers->second_field_draw.frame = buffers->first_field_draw.frame;
    buffers->second_field_draw.frame_address = buffers->first_field_draw.frame_address;
    buffers->second_field_draw.zbuf = buffers->first_field_draw.zbuf;
    buffers->second_field_draw.zbuf_address = buffers->first_field_draw.zbuf_address;
    buffers->second_field_draw.offset = buffers->first_field_draw.offset;
    buffers->second_field_draw.offset_address = buffers->first_field_draw.offset_address;
    buffers->second_field_draw.scissor = buffers->first_field_draw.scissor;
    buffers->second_field_draw.scissor_address = buffers->first_field_draw.scissor_address;
    buffers->second_field_draw.mode = buffers->first_field_draw.mode;
    buffers->second_field_draw.mode_address = buffers->first_field_draw.mode_address;
    buffers->second_field_draw.clamp = buffers->first_field_draw.clamp;
    buffers->second_field_draw.clamp_address = buffers->first_field_draw.clamp_address;
    buffers->second_field_draw.dither = buffers->first_field_draw.dither;
    buffers->second_field_draw.dither_address = buffers->first_field_draw.dither_address;
    buffers->second_field_draw.test = buffers->first_field_draw.test;
    buffers->second_field_draw.test_address = buffers->first_field_draw.test_address;
    {
        DrawEnvironment *draw = &buffers->second_draw;
        DrawEnvironment *field_draw = &buffers->second_field_draw;

        if (D_00428088 == 1) {
            draw->frame.f.page = D_00428104;
            field_draw->frame.f.page = D_00428104;
        }
    }
    buffers->first_clear.first.f.x = (0x800 - (D_00428094 >> 1)) << 4;
    buffers->first_clear.first.f.y = (0x800 - (D_00428098 >> 1)) << 4;
    buffers->first_clear.second.f.x = ((D_00428094 >> 1) + 0x800) << 4;
    buffers->first_clear.second.f.y = ((D_00428098 >> 1) + 0x800) << 4;
    buffers->second_clear.first.f.x = (0x800 - (D_00428094 >> 1)) << 4;
    buffers->second_clear.first.f.y = (0x800 - (D_00428098 >> 1)) << 4;
    buffers->second_clear.second.f.x = ((D_00428094 >> 1) + 0x800) << 4;
    buffers->second_clear.second.f.y = ((D_00428098 >> 1) + 0x800) << 4;
    D_0042802C = (s32)((*(volatile u64 *)0x12001000 >> 13) & 1);
    D_00428030 = 0;
    if (D_00428078) {
        sceGsSetHalfOffset_00101230(&buffers->first_draw, 0x800, 0x800, D_0042802C);
        set_centered_gs_xyoffset(&buffers->first_field_draw, 0x800, 0x800, D_0042802C);
    } else {
        sceGsSetHalfOffset_00101230(&buffers->first_draw, 0x800, 0x800, 0);
        set_centered_gs_xyoffset(&buffers->first_field_draw, 0x800, 0x800, 0);
    }
    {
        u32 frame, first, second;

        packet = (u8 *)((u32)D_00412ED0 | 0x20000000);
        frame = D_00428104 | ((D_004280D4 << 24) | (((D_004280A4 + 0x3F) >> 6) << 16));
        first = ((0x800 - (D_004280A8 >> 1)) << 20) | ((0x800 - (D_004280A4 >> 1)) << 4);
        second = (((D_004280A8 >> 1) + 0x800) << 20) | (((D_004280A4 >> 1) + 0x800) << 4);
        ((ClearPacket *)packet)->output.frame = frame;
        ((ClearPacket *)packet)->output.width = D_004280A4 << 16;
        ((ClearPacket *)packet)->output.height = D_004280A8 << 16;
        ((ClearPacket *)packet)->output.first = first;
        ((ClearPacket *)packet)->output.second = second;
        frame = D_004280F4 | ((D_004280CC << 24) | (((D_00428094 + 0x3F) >> 6) << 16));
        first = ((0x800 - (D_00428098 >> 1)) << 20) | ((0x800 - (D_00428094 >> 1)) << 4);
        second = (((D_00428098 >> 1) + 0x800) << 20) | (((D_00428094 >> 1) + 0x800) << 4);
        ((ClearPacket *)packet)->render.frame = frame;
        ((ClearPacket *)packet)->render.width = D_00428094 << 16;
        ((ClearPacket *)packet)->render.height = D_00428098 << 16;
        ((ClearPacket *)packet)->render.first = first;
        ((ClearPacket *)packet)->render.second = second;
    }
    wait_or_read_vif1_gif_busy_flags(0, 0);
    *(volatile u32 *)0x1000A010 = 0;
    *(volatile u32 *)0x1000A020 = 0;
    *(volatile u32 *)0x1000A030 = (u32)D_00412EB0;
    *(volatile u32 *)0x1000E010 = 4;
    asm volatile { sync }
    *(volatile u32 *)0x1000A000 = 0x145;
    asm volatile { sync }
    wait_or_read_vif1_gif_busy_flags(0, 0);
    func_00146770(settings->unknown_10, settings->unknown_14, settings->unknown_16, settings->unknown_18,
                  settings->unknown_1C, settings->unknown_20, settings->unknown_21);
    {
        u32 zbuf;
        u32 frame;
        zbuf = (D_004280DC << 24) | D_00428110;
        frame = D_00428104 | ((D_004280D4 << 24) | (((D_0042809C + 0x3F) >> 6) << 16));
        packet = (u8 *)((u32)D_00412660 | 0x20000000);

        ((CopyTag *)packet)->loops = (D_0042809C >> 6) * 10 + 12;
        ((CopyTag *)packet)->count = ((D_0042809C >> 6) * 10 + 11) | 0x8000;
        packet = (u8 *)((u32)D_00412680 | 0x20000000);
        ((CopyPacket *)packet)->frame = frame;
        ((CopyPacket *)packet)->zbuf = zbuf;
        ((CopyPacket *)packet)->right = D_004280A4 - 1;
        ((CopyPacket *)packet)->bottom = D_004280A8 - 1;
        ((CopyPacket *)packet)->left = (0x800 - (D_004280A4 >> 1)) << 4;
        ((CopyPacket *)packet)->top = (0x800 - (D_004280A8 >> 1)) << 4;
        ((CopyPacket *)packet)->texture =
            ((D_004280CC << 20) | ((D_004280F4 << 5) | (((D_00428094 + 0x3F) >> 6) << 14))) | 0xA8000000;
        ((CopyPacket *)packet)->texture_right = ((D_00428094 - 1) << 14) | 10;
        ((CopyPacket *)packet)->texture_bottom = (D_00428098 - 1) << 2;
        ((CopyPacket *)packet)->has_dither = (D_004280D4 & 2) ? 1 : 0;
    }
    rebuild_gs_overlay_packet_layout();
    func_00148930();
    asm volatile { sync }
    adjust_gs_display_origin(0, 0);
    D_00428040 = D_0042803C = D_00428074 != 3 ? 1.0f : 1.2f;
    D_00428070 = 0;
}
