#include "common.h"

#define SWAP16(value) ((((value) >> 8) & 0xFF) | (((value) << 8) & 0xFF00))

typedef struct Chunk {
    u8 *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct StreamTable {
    u8 pad_00[0x18];
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    s32 (*count)(Stream *, s32);
} StreamTable;

struct Stream {
    StreamTable *table;
};

typedef struct Header {
    u8 pad_000[0x48];
    s32 unknown_048;
    s32 unknown_04C;
    s32 unknown_050;
    s32 unknown_054;
    s32 unknown_058;
    s32 unknown_05C;
    s32 unknown_060;
    s32 unknown_064;
    s32 unknown_068;
    s32 loops;
    s32 unknown_070;
    s32 unknown_074;
    s32 unknown_078;
    s32 unknown_07C;
    u8 pad_080[0x248];
    s16 unknown_2C8;
    s16 unknown_2CA;
    s16 unknown_2CC;
    s16 unknown_2CE;
    s16 unknown_2D0;
    u8 pad_2D2[4];
    s8 unknown_2D6;
    u8 unknown_2D7[0x11];
    s16 unknown_2E8;
    s16 unknown_2EA;
    s16 unknown_2EC;
    s8 unknown_2EE;
    void *unknown_2F0;
    s32 unknown_2F4;
} Header;

extern const char *D_003C4884;

void *memcpy(void *, const void *, u32);

s32 func_001284F0(const char *);

s32 func_0015B9F0(void *arg0, s32 arg1, s32 arg2, Stream *arg3)
{
    Chunk chunk;
    s32 i;
    s32 size = arg1 * arg2;

    arg3->table->get(arg3, 0, size, &chunk);
    if (chunk.size < size) {
        arg3->table->unget(arg3, 0, &chunk);
        return 0;
    }
    if (arg1 == 4) {
        s32 *from = arg0;
        s32 *to = (s32 *)chunk.data;
        for (i = 0; i < arg2; i++) {
            s32 value = *from++;
            *to++ =
                ((u32)value >> 24) | (value << 24) | (((value << 8) & 0xFF0000) | ((value >> 8) & 0xFF00));
        }
    } else if (arg1 == 2) {
        s16 *from = arg0;
        s16 *to = (s16 *)chunk.data;
        for (i = 0; i < arg2; i++) {
            *to++ = SWAP16(*from);
            from++;
        }
    } else if (arg1 == 1) {
        memcpy(chunk.data, arg0, (u16)arg2);
    } else {
        for (;;) {
        }
    }
    arg3->table->put(arg3, 1, &chunk);
    return arg2;
}

#define WRITE(variable, number)                                                                              \
    variable = (number);                                                                                     \
    if (1 != func_0015B9F0(&variable, sizeof(variable), 1, file)) {                                          \
        return 0;                                                                                            \
    }

s32 func_0015CB30(Header *header, Stream *file)
{
    Chunk info;
    u16 magic;
    s16 offset;
    s8 byte;
    s16 half;
    s32 word;
    s32 size;
    s32 i;
    s32 written;
    s32 end;
    s32 available;
    s32 length = func_001284F0(D_003C4884);

    file->table->get(file, 0, 0x7FFFFFFF, &info);
    available = info.size;
    file->table->unget(file, 0, &info);
    if (available < header->unknown_048 + 4) {
        return 0;
    }
    do {
        WRITE(magic, 0x8000)
        WRITE(offset, header->unknown_048)
        size = 0;
        WRITE(byte, header->unknown_04C)
        size += 1;
        WRITE(byte, header->unknown_050)
        size += 1;
        WRITE(byte, header->unknown_054)
        size += 1;
        WRITE(byte, header->unknown_058)
        size += 1;
        WRITE(word, header->unknown_05C)
        size += 4;
        WRITE(word, header->unknown_060)
        size += 4;
        WRITE(half, header->unknown_064)
        size += 2;
        WRITE(byte, 4)
        size += 1;
        if (header->unknown_2D0 == 0) {
            byte = 0;
        } else {
            byte = 8;
        }
        if (func_0015B9F0(&byte, sizeof(byte), 1, file) != 1) {
            return 0;
        }
        size += 1;
        WRITE(word, 0)
        size += 4;
        WRITE(half, header->unknown_2C8)
        size += 2;
        WRITE(half, header->unknown_2CC)
        size += 2;
        WRITE(half, header->unknown_2CA)
        size += 2;
        WRITE(half, header->unknown_2CE)
        size += 2;
        if (header->loops > 0) {
            WRITE(half, header->unknown_068)
            size += 2;
            WRITE(half, header->loops)
            size += 2;
            for (i = 0; i < header->loops; i++) {
                WRITE(half, i)
                size += 2;
                WRITE(half, 1)
                size += 2;
                WRITE(word, header->unknown_070)
                size += 4;
                WRITE(word, header->unknown_074)
                size += 4;
                WRITE(word, header->unknown_078)
                size += 4;
                WRITE(word, header->unknown_07C)
                size += 4;
            }
        }
        if (header->unknown_2D6 == 1) {
            if (header->loops == 0) {
                WRITE(word, 0)
                size += 4;
            }
            WRITE(word, 0x41494E46)
            size += 4;
            WRITE(word, 24)
            size += 4;
            if (func_0015B9F0(header->unknown_2D7, 1, 16, file) != 16) {
                return 0;
            }
            size += 16;
            WRITE(half, header->unknown_2E8)
            size += 2;
            WRITE(half, 0)
            size += 2;
            WRITE(half, header->unknown_2EA)
            size += 2;
            WRITE(half, header->unknown_2EC)
            size += 2;
        }
        if (header->unknown_2EE == 1) {
            if (header->loops == 0) {
                WRITE(word, 0)
                size += 4;
            }
            WRITE(word, 0x43494E46)
            size += 4;
            WRITE(word, header->unknown_2F4)
            size += 4;
            if (header->unknown_2F4 != 0 && header->unknown_2F0 != 0) {
                written = func_0015B9F0(header->unknown_2F0, 1, header->unknown_2F4, file);
                if (written != header->unknown_2F4)
                    goto fail;
                size += written;
            }
        }

    } while (0);
    end = header->unknown_048 - length;
    byte = 0;
    for (; size < end; size++) {
        if (func_0015B9F0(&byte, 1, 1, file) != 1) {
            return 0;
        }
    }
    if (func_0015B9F0(D_003C4884, 1, length, file) == length) {
        size += length;
        return size + 4;
    }
fail:
    return 0;
}
