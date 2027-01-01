#include "bit_reader.h"

typedef struct Reader {
    u32 code;
    u32 width;
    u32 height;
    u32 aspect;
    u32 rate;
    u32 bit_rate;
    u32 marker;
    u32 buffer_size;
    u32 constrained;
    u32 has_intra_matrix;
    u32 has_other_matrix;
    u8 unknown_02C[8];
    u32 extension_code;
    s32 offset_count;
    u8 unknown_03C[4];
    u32 extension;
    u32 profile;
    u32 progressive;
    u32 chroma;
    u32 width_high;
    u32 height_high;
    u32 bit_rate_high;
    u32 buffer_size_high;
    u32 low_delay;
    u32 rate_numerator;
    u32 rate_denominator;
    u32 video_format;
    u32 has_colours;
    u32 primaries;
    u32 transfer;
    u32 matrix;
    u32 display_width;
    u32 display_height;
    u32 scalable_mode;
    u32 layer;
    u32 lower_width;
    u32 lower_height;
    u32 horizontal_m;
    u32 horizontal_n;
    u32 vertical_m;
    u32 vertical_n;
    u32 picture_mux;
    u32 mux_to_progressive;
    u32 mux_order;
    u32 mux_factor;
    u8 unknown_0B8[0x4C];
    u32 f_code[2][2];
    u32 dc_precision;
    u32 structure;
    u32 top_first;
    u32 frame_dct;
    u32 concealment;
    u32 scale_type;
    u32 intra_format;
    u32 alternate_scan;
    u32 repeat_first;
    u32 chroma_420;
    u32 progressive_frame;
    u32 has_composite;
    u32 v_axis;
    u32 field_sequence;
    u32 sub_carrier;
    u32 burst_amplitude;
    u32 carrier_phase;
    u32 has_chroma_intra_matrix;
    u32 has_chroma_other_matrix;
    u32 offset_x[3];
    u32 offset_y[3];
    u32 reference_select;
    u32 forward_reference;
    u32 backward_reference;
    u32 lower_reference;
    u32 lower_x;
    u32 lower_y;
    u32 weight_code;
    u32 lower_progressive;
    u32 lower_deinterlace;
    u32 is_copyrighted;
    u32 copyright_id;
    u32 is_original;
    u32 reserved;
    u32 copyright_high;
    u32 copyright_middle;
    u32 copyright_low;
    u8 unknown_1B8[0x130];
    f64 base_rate;
    f64 frame_rate;
    u32 full_bit_rate;
    u32 full_buffer_size;
    u8 unknown_300[0x28];
    s32 unknown_328;
    s32 unknown_32C;
    s32 is_scalable;
    s32 is_spatial;
    s32 blocks;
    u8 unknown_33C[0xE4];
    s32 unknown_420;
    u8 unknown_424[0xB8];
    s32 kind;
    u8 unknown_4E0[0x14];
    s32 extensions;
    u8 unknown_4F8[0x58];
    s32 errors;
} Reader;

typedef struct Object {
    u8 unknown_000[0x150];
    s32 unknown_150;
    s32 unknown_154;
    Reader reader;
} Object;

extern const f64 D_0041C720[];
extern const s32 D_0041C7A0[];

void func_00177498(Reader *);
void func_00177560(Reader *);
void func_00177700(Reader *);
void func_00177750(Reader *);
void func_001777C0(Reader *);

#define SKIP_MATRIX()                                                                                        \
    {                                                                                                        \
        s32 i;                                                                                               \
        for (i = 0; i < 64; i++) {                                                                           \
            SKIP_BITS(8);                                                                                    \
        }                                                                                                    \
    }

u8 *func_001784E8(Object *arg0, u8 *arg1)
{
    Reader *reader = &arg0->reader;
    u8 *data;
    u32 window;
    u32 word;
    s32 bit;
    s32 bits;
    u32 id;

    reader->extensions++;
    START_BITS(arg1);
    GET_WORD(reader->extension_code);
    GET_BITS(reader->extension, 4);
    if ((reader->unknown_328 != 0 && reader->unknown_328 != 16) ||
        (reader->unknown_32C != 0 && reader->unknown_32C != reader->extension))
        reader->errors++;
    if ((reader->kind != 1 && (reader->extension == 1 || reader->extension == 2 || reader->extension == 5)) ||
        (reader->kind != 3 && (reader->extension == 3 ||
                               (reader->extension == 4 || reader->extension == 7 || reader->extension == 8 ||
                                reader->extension == 9 || reader->extension == 10))))
        reader->errors++;
    switch (reader->extension) {
    case 1:
        GET_BITS(reader->profile, 8);
        GET_BITS(reader->progressive, 1);
        GET_BITS(reader->chroma, 2);
        GET_BITS(reader->width_high, 2);
        GET_BITS(reader->height_high, 2);
        GET_BITS(reader->bit_rate_high, 12);
        GET_BITS(reader->marker, 1);
        GET_BITS(reader->buffer_size_high, 8);
        GET_BITS(reader->low_delay, 1);
        GET_BITS(reader->rate_numerator, 2);
        GET_BITS(reader->rate_denominator, 5);
        reader->blocks = D_0041C7A0[reader->chroma];
        func_00177498(reader);
        func_00177560(reader);
        reader->full_bit_rate = (reader->bit_rate_high << 18) | reader->bit_rate;
        reader->full_buffer_size = (reader->buffer_size_high << 10) | reader->buffer_size;
        reader->base_rate = D_0041C720[reader->rate];
        reader->frame_rate =
            reader->base_rate * (reader->rate_numerator + 1) / (reader->rate_denominator + 1);
        break;
    case 2:
        GET_BITS(reader->video_format, 3);
        GET_BITS(reader->has_colours, 1);
        if (reader->has_colours != 0) {
            GET_BITS(reader->primaries, 8);
            GET_BITS(reader->transfer, 8);
            GET_BITS(reader->matrix, 8);
        }
        GET_BITS(reader->display_width, 14);
        GET_BITS(reader->marker, 1);
        GET_BITS(reader->display_height, 14);
        func_00177560(reader);
        break;
    case 3:
        GET_BITS(reader->has_intra_matrix, 1);
        if (reader->has_intra_matrix != 0) {
            SKIP_MATRIX()
        }
        GET_BITS(reader->has_other_matrix, 1);
        if (reader->has_other_matrix != 0) {
            SKIP_MATRIX()
        }
        GET_BITS(reader->has_chroma_intra_matrix, 1);
        if (reader->has_chroma_intra_matrix != 0) {
            SKIP_MATRIX()
        }
        GET_BITS(reader->has_chroma_other_matrix, 1);
        if (reader->has_chroma_other_matrix != 0) {
            SKIP_MATRIX()
        }
        func_001777C0(reader);
        break;
    case 4:
        GET_BITS(reader->is_copyrighted, 1);
        GET_BITS(reader->copyright_id, 8);
        GET_BITS(reader->is_original, 1);
        GET_BITS(reader->reserved, 7);
        GET_BITS(reader->marker, 1);
        GET_BITS(reader->copyright_high, 20);
        GET_BITS(reader->marker, 1);
        GET_BITS(reader->copyright_middle, 22);
        GET_BITS(reader->marker, 1);
        GET_BITS(reader->copyright_low, 22);
        break;
    case 5:
        reader->is_scalable = 1;
        GET_BITS(reader->scalable_mode, 2);
        GET_BITS(reader->layer, 4);
        if (reader->scalable_mode == 1) {
            GET_BITS(reader->lower_width, 14);
            GET_BITS(reader->marker, 1);
            GET_BITS(reader->lower_height, 14);
            GET_BITS(reader->horizontal_m, 5);
            GET_BITS(reader->horizontal_n, 5);
            GET_BITS(reader->vertical_m, 5);
            GET_BITS(reader->vertical_n, 5);
        } else if (reader->scalable_mode == 3) {
            GET_BITS(reader->picture_mux, 1);
            if (reader->picture_mux != 0) {
                GET_BITS(reader->mux_to_progressive, 1);
            }
            GET_BITS(reader->mux_order, 3);
            GET_BITS(reader->mux_factor, 3);
        }
        break;
    case 7:
        func_00177700(reader);
        {
            s32 i;
            for (i = 0; i < reader->offset_count; i++) {
                GET_BITS(reader->offset_x[i], 16);
                GET_BITS(reader->marker, 1);
                GET_BITS(reader->offset_y[i], 16);
                GET_BITS(reader->marker, 1);
            }
        }
        break;
    case 8:
        GET_BITS(reader->f_code[0][0], 4);
        GET_BITS(reader->f_code[0][1], 4);
        GET_BITS(reader->f_code[1][0], 4);
        GET_BITS(reader->f_code[1][1], 4);
        GET_BITS(reader->dc_precision, 2);
        GET_BITS(reader->structure, 2);
        GET_BITS(reader->top_first, 1);
        GET_BITS(reader->frame_dct, 1);
        GET_BITS(reader->concealment, 1);
        GET_BITS(reader->scale_type, 1);
        GET_BITS(reader->intra_format, 1);
        GET_BITS(reader->alternate_scan, 1);
        GET_BITS(reader->repeat_first, 1);
        GET_BITS(reader->chroma_420, 1);
        GET_BITS(reader->progressive_frame, 1);
        GET_BITS(reader->has_composite, 1);
        if (reader->has_composite != 0) {
            GET_BITS(reader->v_axis, 1);
            GET_BITS(reader->field_sequence, 3);
            GET_BITS(reader->sub_carrier, 1);
            GET_BITS(reader->burst_amplitude, 7);
            GET_BITS(reader->carrier_phase, 8);
        }
        func_00177498(reader);
        func_00177750(reader);
        if (reader->unknown_420 == 0)
            arg0->unknown_150 = 0;
        break;
    case 9:
        reader->is_spatial = 1;
        GET_BITS(reader->lower_reference, 10);
        GET_BITS(reader->marker, 1);
        GET_BITS(reader->lower_x, 15);
        GET_BITS(reader->marker, 1);
        GET_BITS(reader->lower_y, 15);
        GET_BITS(reader->weight_code, 2);
        GET_BITS(reader->lower_progressive, 1);
        GET_BITS(reader->lower_deinterlace, 1);
        break;
    case 10:
        GET_BITS(reader->reference_select, 2);
        GET_BITS(reader->forward_reference, 10);
        GET_BITS(reader->marker, 1);
        GET_BITS(reader->backward_reference, 10);
        break;
    default:
        reader->errors++;
        break;
    }
    bits = bit + (data - arg1) * 8 - 64;
    reader->unknown_328 = 0;
    reader->unknown_32C = 0;
    return arg1 + (bits + 7) / 8;
}
