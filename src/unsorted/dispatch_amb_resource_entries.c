#include "m2c_prelude.h"

typedef struct AmbFile {
    u8 unknown_00[0x10];
    s32 count;
} AmbFile;
typedef struct ResourceHeader {
    u8 unknown_00;
    char signature[3];
} ResourceHeader;
extern char D_00420F78[], D_00420F80[], D_00420F88[], D_00420F90[], D_00420F98[], D_00420FA0[];
extern void dispatch_registered_resource_format(void *);
extern ResourceHeader *get_resource_header_entry(AmbFile *, s32);
extern void func_002D8AE0(void *);
extern s32 strncmp_001287D8(const char *, const char *, u32);

void dispatch_amb_resource_entries(AmbFile *file)
{
    s32 i;

    dispatch_registered_resource_format(file);
    for (i = 0; i < file->count; i++) {
        ResourceHeader *entry = get_resource_header_entry(file, i);
        char *signature = entry->signature;

        if (entry != 0) {
        if (strncmp_001287D8(signature, D_00420F78, 3) == 0)
            dispatch_registered_resource_format(entry);
        else if (strncmp_001287D8(signature, D_00420F80, 3) == 0)
            dispatch_registered_resource_format(entry);
        else if (strncmp_001287D8(signature, D_00420F88, 3) == 0)
            dispatch_registered_resource_format(entry);
        else if (strncmp_001287D8(signature, D_00420F90, 3) == 0)
            dispatch_registered_resource_format(entry);
        else if (strncmp_001287D8(signature, D_00420F98, 3) == 0)
            func_002D8AE0(entry);
        else if (strncmp_001287D8(signature, D_00420FA0, 3) == 0)
            dispatch_registered_resource_format(entry);
        }
    }
}
