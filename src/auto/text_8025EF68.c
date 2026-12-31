// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8025EF68 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0xD80];
    /* 0xD88 */ s32 unk_0xD88;
} UnkStruct_8025EF68;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u8 fn_801F36D4(void* actor, s32 arg1);

BOOL fn_8025EF68(UnkStruct_8025EF68* self, s32 id) {
    void* actor;

    if (self->unk_0xD88 == id) {
        return TRUE;
    }
    if (self->unk_0xD88 >= 0) {
        return FALSE;
    }
    actor = fn_801F666C(fn_801F856C(), id);
    if (actor != NULL) {
        if (fn_801F36D4(actor, self->unk_0x004)) {
            self->unk_0xD88 = id;
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}
