#include "m2c_prelude.h"
M2C_UNK func_00320A60();
M2C_UNK func_00320B50();
typedef struct { u8 pad[2]; u8 a; u8 b; } Data;

void func_001B19A0(Data *arg0, s32 arg1)
{
    s32 i, j, k, l, m;
    if (arg1 == -1) {
        i = 0;
        do {
            if (i == -1) {
                j = 0;
                do {
                    if (j == -1) {
                        k = 0;
                        do {
                            if (k == -1) {
                                l = 0;
                                do {
                                    if (l == -1) {
                                        m = 0;
                                        do {
                                            func_001B19A0(arg0, m);
                                            m++;
                                        } while (m < 2);
                                    } else {
                                        func_00320B50(l, arg0->a);
                                        func_00320A60(l, arg0->b);
                                    }
                                    l++;
                                } while (l < 2);
                            } else {
                                func_00320B50(k, arg0->a);
                                func_00320A60(k, arg0->b);
                            }
                            k++;
                        } while (k < 2);
                    } else {
                        func_00320B50(j, arg0->a);
                        func_00320A60(j, arg0->b);
                    }
                    j++;
                } while (j < 2);
            } else {
                func_00320B50(i, arg0->a);
                func_00320A60(i, arg0->b);
            }
            i++;
        } while (i < 2);
    } else {
        func_00320B50(arg1, arg0->a);
        func_00320A60(arg1, arg0->b);
    }
}
