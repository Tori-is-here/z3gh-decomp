extern void prepare_character_input_mapping_cache(void *actor);
extern void update_character_script_input_state(void *actor);
extern int match_character_script_input_button_mask(void *actor, short mask, short option);
extern int match_character_script_input_direction_mask(void *actor, short mask);
extern int func_001AAD10(void *actor, short mask);

short query_character_script_input_mask(void *actor, short mask)
{
    short first = 0;
    short second = 0;
    short third = 0;
    prepare_character_input_mapping_cache(actor);
    update_character_script_input_state(actor);
    if ((mask & 0x0f) != 0) {
        first = 1;
        do {
            if (match_character_script_input_button_mask(actor, first, 0) != 0)
                break;
            first <<= 1;
        } while (first <= 8);
    }
    if ((mask & 0xf0) != 0) {
        second = 16;
        do {
            if (match_character_script_input_direction_mask(actor, second) != 0)
                break;
            second <<= 1;
        } while (second <= 128);
    }
    if ((mask & 0x300) != 0) {
        third = 256;
        do {
            if (func_001AAD10(actor, third) != 0)
                break;
            third <<= 1;
        } while (third <= 512);
    }
    return (short)(mask & (third | (first | second)));
}
