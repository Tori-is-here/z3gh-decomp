typedef signed char s8;
extern s8 * volatile D_00427E98;
extern s8 * volatile D_00427E94;
extern volatile int D_00427E9C;
void move_audio_route_to_order_tail(int route_index)
{
    int position;
    s8 *order;
    int count;
    if (D_00427E98[route_index] != 0) {
        order = D_00427E94;
        count = D_00427E9C;
        if (route_index != (count + order)[-1]) {
            position = 0;
            while (D_00427E94[position] != route_index) ++position;
            while (position < D_00427E9C - 1) {
                s8 value;
                s8 *source = D_00427E94;
                value = (position + source)[1];
                D_00427E94[position] = value;
                ++position;
            }
            order = D_00427E94;
            count = D_00427E9C;
            (count + order)[-1] = route_index;
        }
    }
}
