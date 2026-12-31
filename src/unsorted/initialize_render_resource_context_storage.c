#include "m2c_prelude.h"

typedef struct Image {
    s32 unknown_00, flags, format;
    s16 log_width, log_height, width, height;
    s32 data_offset, size;
    s32 has_palette, palette_format, unknown_24, palette_size;
    s16 detail_bias, detail_shift;
} Image;

typedef struct Upload {
    u64 dma_tag, vif_codes, gif_tag, gif_registers;
    s16 source_base;
    s16 source_width;
    s16 destination_base;
    s16 destination_width;
    u64 transfer_register, position, position_register;
    s32 width, height;
    u64 size_register, direction, direction_register;
    s32 data_tag, data_address;
    u64 data_codes;
} Upload;

typedef struct PaletteUpload {
    u64 dma_tag, vif_codes, gif_tag, gif_registers;
    s32 source;
    s16 destination_base;
    s8 destination_width, destination_format;
    u64 transfer_register, position, position_register;
    s32 width, height;
    u64 size_register, direction, direction_register;
    s32 data_tag, data_address;
    u64 data_codes;
} PaletteUpload;

typedef struct Flush {
    u64 dma_tag, vif_codes, gif_tag, gif_registers, value, address;
} Flush;

typedef struct Packet {
    Upload uploads[4];
    Flush upload_end;
    u64 use_tag, use_codes, use_gif_tag, use_gif_registers;
    s32 filter, detail;
    s64 filter_register;
    s64 texture, texture_register;
    PaletteUpload palette;
    Flush palette_end;
} Packet;

typedef struct Context {
    Image *image;
    s32 unknown_04;
    Packet *packet;
    s16 base;
    u8 unknown_0E[6];
    u32 upload_address, use_address;
    s32 unknown_1C;
    s16 palette_base;
    s8 unknown_22;
    s8 palette_index;
    s32 palette_data;
    u32 palette_address;
} Context;

extern s32 D_00428010;
extern void *allocate_16byte_aligned_block_from_end(s32);

/* Builds the packets that load a texture, its smaller versions and its palette, and the one that selects it.
 */
void initialize_render_resource_context_storage(s8 *storage, Context *context)
{
    Image *image;
    s32 base;
    s32 size;
    s32 area;
    s32 count;
    s64 texture;
    s32 data;
    s32 width;
    s32 height;
    Upload *upload;
    Packet *packet;
    s32 levels;

    image = context->image;
    levels = (image->flags >> 2) & 3;
    packet = context->packet;
    if (packet == NULL) {
        packet =
            (Packet *)((u8 *)allocate_16byte_aligned_block_from_end((image->has_palette ? 0xA0 : 0) + 0x230 -
                                                                    (3 - levels) * (s32)sizeof(Upload)) -
                       (3 - levels) * (s32)sizeof(Upload));
        context->packet = packet;
    }
    context->palette_address = 0;
    if (storage[0] != 2) {
        context->upload_address = (u32)&packet->uploads[3 - levels] & 0x0FFFFFFF;
        context->use_address = (u32)&packet->use_tag & 0x0FFFFFFF;
    } else {
        context->upload_address = 0;
        context->use_address = 0;
    }
    packet->upload_end.dma_tag = 0x10000002;
    packet->upload_end.vif_codes = 0x5000000200000000;
    packet->upload_end.gif_tag = 0x1000000000000001;
    packet->upload_end.gif_registers = 0xE;
    packet->upload_end.value = 0;
    packet->upload_end.address = 0x3F;
    packet->use_tag = 0x60000003;
    packet->use_codes = 0x5000000300000000;
    packet->use_gif_tag = 0x2000000000000001;
    packet->use_gif_registers = 0xEE;
    count = image->flags < 0;
    packet->filter = (image->detail_shift << 19) | 0x200 | (image->flags & 0x1FD);
    packet->detail = image->detail_bias;
    packet->filter_register = count + 0x14;
    width = image->width;
    height = image->height;
    base = context->base;
    packet->texture_register = count + 6;
    texture = (s64)((image->log_width << 26) | (base | (image->format << 20))) |
              ((s64)image->log_height << 30) | 0x400000000 | (((s64)(image->flags >> 9) & 3) << 35) |
              ((s64)context->palette_base << 37) | ((s64)image->palette_format << 51) | 0x2000000000000000;
    if ((image->format & 7) < 3)
        texture |= ((width + 0x3F) >> 6) << 14;
    else
        texture |= ((width + 0x7F) >> 7) << 15;
    packet->texture = texture;
    upload = &packet->uploads[3];
    count = levels + 1;
    data = D_00428010 + image->data_offset;
    size = image->size;
    area = size;
    if (image->format == 1)
        area = size * 4 / 3;
    while (count--) {
        upload->dma_tag = 0x10000005;
        upload->vif_codes = 0x5000000500000000;
        upload->gif_tag = 0x4000000000000001;
        upload->gif_registers = 0xEEEE;
        upload->source_width = ((width + 0x3F) >> 6) | (image->format << 8);
        upload->destination_base = base;
        if ((image->format & 7) < 3)
            upload->destination_width = ((width + 0x3F) >> 6) | (image->format << 8);
        else
            upload->destination_width = (((width + 0x7F) >> 7) << 1) | (image->format << 8);
        upload->transfer_register = 0x50;
        upload->position = 0;
        upload->position_register = 0x51;
        upload->width = width;
        upload->height = height;
        upload->size_register = 0x52;
        upload->direction = 0;
        upload->direction_register = 0x53;
        upload->data_tag = (((size + 15) >> 4) + 2) | 0x30000000;
        upload->data_address = data;
        upload->data_codes = 0;
        data += size + 0x20;
        base += (area + 0xFF) >> 8;
        size >>= 2;
        area >>= 2;
        width >>= 1;
        height >>= 1;
        upload--;
    }
    if (image->has_palette) {
        PaletteUpload *palette = &packet->palette;
        Flush *end;

        if (storage[0] != 2)
            context->palette_address = (u32)palette & 0x0FFFFFFF;
        palette->dma_tag = 0x10000005;
        palette->vif_codes = 0x5000000500000000;
        palette->gif_tag = 0x4000000000000001;
        palette->gif_registers = 0xEEEE;
        palette->source = (image->palette_format << 24) | 0x10000;
        palette->destination_base = context->palette_base;
        palette->destination_width = 1;
        palette->destination_format = image->palette_format;
        palette->transfer_register = 0x50;
        palette->position = 0;
        palette->position_register = 0x51;
        switch (image->format & 7) {
        case 3:
            palette->width = 16;
            palette->height = 16;
            break;
        case 4:
            palette->width = 8;
            palette->height = 2;
            break;
        }
        palette->size_register = 0x52;
        palette->direction = 0;
        palette->direction_register = 0x53;
        palette->data_tag = (((image->palette_size + 15) >> 4) + 2) | 0x30000000;
        palette->data_address = context->palette_data + (image->palette_size + 0x20) * context->palette_index;
        palette->data_codes = 0;
        end = (Flush *)(palette + 1);
        end->dma_tag = 0x60000002;
        end->vif_codes = 0x5000000200000000;
        end->gif_tag = 0x1000000000000001;
        end->gif_registers = 0xE;
        end->value = 0;
        end->address = 0x3F;
    }
}
