#include "m2c_prelude.h"

extern void teardown_character_render_records(void);
extern void func_001CA290(void);
void teardown_character_render_records_and_reinitialize(void)
{
    teardown_character_render_records();
    func_001CA290();
}
