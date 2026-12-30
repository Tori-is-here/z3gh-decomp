#include "m2c_prelude.h"

u8 * func_001A71D0();
M2C_UNK func_0020C760();
M2C_UNK dispatch_registered_resource_format();
u8 * get_resource_header_entry();
s32 initialize_resource_descriptor();
M2C_UNK release_file_request();
s32 strncmp_001287D8();
extern M2C_UNK D_00422348[];
extern s32 D_00427A5C;

void func_00249140(s32 arg0, s32 arg1)
{
    s32 a2;
    s32 *s0;
    s32 *s3;
    s32 *s2;
    s32 *s5;
    s32 i;
    s32 *s4;
    a2 = arg0 * 0x480;
    arg0 = D_00427A5C + a2;
    s3 = (s32 *)(((u8 *)(arg1 * 0x220)) + arg0 + 0x50);
    s0 = (s32 *)s3[0];
    if (s0 != 0) {
        s3[0] = s0[0x10];
        s3[1] = ((s32 *)s0[0x10])[0x14];
        dispatch_registered_resource_format(s3[1]);
        s0[0x10] = 0;
        release_file_request(s0, 0);
        s3[2] = 2;
        s3[3] = 2;
        s3[4] = 2;
        s2 = (s32 *)s3[1];
        i = 0;
        if (i < s2[4]) {
            s0 = s3;
            do {
                s5 = (s32 *)func_001A71D0(s2, i);
                s4 = (s32 *)get_resource_header_entry(s2, i);
                if (s5[2] >= 0) {
                    dispatch_registered_resource_format(s4);
                } else {
                    if (strncmp_001287D8(s4, D_00422348, 4) == 0) {
                        func_0020C760(s4);
                    }
                }
                s0[8] = (s32)s4;
                if (s5[2] == 1) {
                    s0[0x48] = initialize_resource_descriptor(s0[8], 0);
                }
                i++;
                s0++;
            } while (i < s2[4]);
        }
        s3[5] = 1;
    }
}
