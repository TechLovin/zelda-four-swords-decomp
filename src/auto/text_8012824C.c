// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8012824C {
    /* 0x000 */ u8 pad_0x0[0x1A0];
    /* 0x1A0 */ u32 unk_0x1A0; // actor type
} UnkActor_8012824C;

typedef struct UnkActorList_8012824C {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 ids[1]; // actor ids, real length unknown
} UnkActorList_8012824C;

u8 fn_8023077C(void);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80126A4C(UnkActor_8012824C* self, u32 state);

u8 fn_8012824C(UnkActorList_8012824C* list) {
    s32 i;

    fn_8023077C();
    for (i = 0; i < list->count; i++) {
        UnkActor_8012824C* actor = fn_801F666C(fn_801F856C(), list->ids[i]);

        if (actor != NULL) {
            if (actor->unk_0x1A0 != 'FZRA') {
                return FALSE;
            }
            fn_80126A4C(actor, 5);
        }
    }
    return TRUE;
}
