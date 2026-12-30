typedef struct DispatchRecord DispatchRecord;
struct DispatchRecord {
    unsigned char pad[0x14];
    void (*callback)(DispatchRecord *);
    unsigned int word18;
    unsigned int word1c;
    unsigned int flags;
    DispatchRecord *next;
};
extern DispatchRecord *D_004D2654[];
extern DispatchRecord D_004D26E0;
extern void queue_zbuf_register_update(unsigned int, unsigned int);

void dispatch_record_word_14_when_no_0x880f_flags_set(void)
{
    DispatchRecord *record = D_004D2654[0];
    queue_zbuf_register_update(2, 0);
    while (record != &D_004D26E0) {
        if (record->callback && !(record->flags & 0x880f)) {
            record->callback(record);
        }
        record = record->next;
    }
}
