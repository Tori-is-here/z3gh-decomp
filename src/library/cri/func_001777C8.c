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
    u8 unknown_1B8[0x10C];
    s32 unknown_2C4;
    s32 unknown_2C8;
    u8 unknown_2CC[0x1C];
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
    u8 unknown_4E0[8];
    s32 sequences;
    u8 unknown_4EC[8];
    s32 extensions;
    u8 unknown_4F8[0x58];
    s32 errors;
    s32 warnings;
} Reader;

typedef struct Object {
    u8 unknown_000[0x150];
    s32 unknown_150;
    s32 unknown_154;
    Reader reader;
} Object;

void func_00177490(Reader *);
void func_00177498(Reader *);
void func_00177560(Reader *);
void func_001777C0(Reader *);

u8 *func_001777C8(Object *arg0, u8 *arg1)
{
    Reader *reader = &arg0->reader;
    u8 *data;
    u32 window;
    u32 word;
    s32 bit;
    s32 bits;
    s32 i;

    reader->kind = 1;
    reader->sequences++;
    if ((reader->unknown_328 != 0 && reader->unknown_328 != 64) || reader->unknown_32C != 0)
        reader->errors++;
    func_00177490(reader);
    START_BITS(arg1);
    GET_WORD(reader->code);
    GET_BITS(reader->width, 12);
    GET_BITS(reader->height, 12);
    GET_BITS(reader->aspect, 4);
    GET_BITS(reader->rate, 4);
    GET_BITS(reader->bit_rate, 18);
    GET_BITS(reader->marker, 1);
    GET_BITS(reader->buffer_size, 10);
    GET_BITS(reader->constrained, 1);
    GET_BITS(reader->has_intra_matrix, 1);
    if (reader->has_intra_matrix != 0) {
        s32 i;
        for (i = 0; i < 64; i++) {
            SKIP_BITS(8);
        }
    }
    GET_BITS(reader->has_other_matrix, 1);
    i = 63;
    if (reader->has_other_matrix != 0) {
        do {
            SKIP_BITS(8);
            i--;
        } while (i >= 0);
    }
    func_00177498(reader);
    func_00177560(reader);
    func_001777C0(reader);
    if (reader->unknown_2C4 == 0)
        reader->errors++;
    if (reader->unknown_2C4 & 0xF)
        reader->warnings++;
    if (reader->unknown_2C8 == 0)
        reader->errors++;
    if (reader->unknown_2C8 & 0xF)
        reader->warnings++;
    if (reader->aspect < 1 || reader->aspect > 4)
        reader->errors++;
    if (reader->rate < 1 || reader->rate > 8)
        reader->errors++;
    if (reader->marker == 0)
        reader->errors++;
    if (reader->constrained != 0)
        reader->errors++;
    bits = bit + (data - arg1) * 8 - 64;
    reader->unknown_328 = 16;
    reader->unknown_32C = 1;
    return arg1 + (bits + 7) / 8;
}
