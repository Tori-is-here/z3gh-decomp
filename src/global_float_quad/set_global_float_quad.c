#include <stdint.h>

/*
 * Address 0x00134430. Stores its four single-precision inputs to the global
 * quad at 0x003A6BE0..0x003F01EF (2004 release). Call sites load values into f12-f15 before
 * entering; the meanings of the four global values and the owning subsystem
 * remain unresolved. This is behavior-level source, not compiler-matched.
 */
void set_global_float_quad(float x, float y, float z, float w)
{
    volatile float *const destination = (volatile float *)0x003A6BE0;
    destination[0] = x;
    destination[1] = y;
    destination[2] = z;
    destination[3] = w;
}
