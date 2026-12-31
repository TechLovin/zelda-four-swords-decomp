// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801282E0 {
    /* 0x000 */ u8 pad_0x0[0x1A0];
    /* 0x1A0 */ u32 unk_0x1A0; // actor type
} UnkActor_801282E0;

typedef struct UnkActorList_801282E0 {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 ids[1]; // actor ids, real length unknown
} UnkActorList_801282E0;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u8 fn_80126EF8(UnkActor_801282E0* self);

u8 fn_801282E0(UnkActorList_801282E0* list) {
    s32 i;

    if (list->count <= 0) {
        return FALSE;
    }
    for (i = 0; i < list->count; i++) {
        UnkActor_801282E0* actor = fn_801F666C(fn_801F856C(), list->ids[i]);

        if (actor == NULL) {
            return FALSE;
        }
        if (actor->unk_0x1A0 != 'FZRA') {
            return FALSE;
        }
        if (!fn_80126EF8(actor)) {
            return FALSE;
        }
    }
    return TRUE;
}
