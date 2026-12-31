#include "m2c_prelude.h"

typedef struct {
    u32 reg[1][16];
    f32 real[16];
} ScriptOperandBanks;

static inline u32 read_script_target_word(const u8 *bytes)
{
    u32 low_half;
    u32 low_bytes;
    u32 word;

    low_half = (u32)bytes[0] | ((u32)bytes[1] << 8);
    low_bytes = (u32)bytes[2] << 16 | low_half;
    word = (u32)bytes[3] << 24 | low_bytes;
    return word;
}

f32 read_script_operand_float(ScriptOperandBanks *ctx, u8 **pc)
{
    s32 token = **pc;
    u32 value;
    s32 offset;
    u32 addition, base;
    s32 bits;
    *pc += 1;

    switch (token >> 4) {
    case 0:
        return ctx->real[token & 0xF];
    case 1:
        value = (u32)*pc;
        *pc += 1;
        bits = (s32)*(s8 *)value;
        return *(f32 *)&bits;
    case 2:
        value = (u32)*pc;
        *pc += 2;
        { u32 low = ((u8 *)value)[0]; u32 high = (u32)(s32)(s8)((u8 *)value)[1] << 8; bits = low | high; }
        return *(f32 *)&bits;
    case 3:
        value = (u32)*pc;
        *pc += 4;
        break;
    case 4:
        value = ctx->reg[0][token & 0xF];
        break;
    case 5:
        offset = *(s8 *)*pc;
        *pc += 1;
        base = ctx->reg[0][token & 0xF]; base += offset; value = base;
        break;
    case 6:
        value = (u32)*pc;
        *pc += 2;
        { u32 low = ((u8 *)value)[0]; u32 high = (u32)(s32)(s8)((u8 *)value)[1] << 8; addition = low | high; }
        base = ctx->reg[0][token & 0xF]; base += addition; value = base;
        break;
    case 7:
        addition = ctx->reg[0][((s32)*(s8 *)*pc >> 4) & 0xF];
        *pc += 1;
        base = ctx->reg[0][token & 0xF]; base += addition; value = base;
        break;
    }
    bits = read_script_target_word((u8 *)value);
    return *(f32 *)&bits;
}
