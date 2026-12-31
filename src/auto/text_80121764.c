// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkActor_80121764 {
    /* 0x000 */ u8 pad_0x0[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 unk_0x1A0; // actor type
} UnkActor_80121764;

typedef struct UnkStruct_80121764 {
    /* 0x000 */ u8 pad_0x0[0x332];
    /* 0x332 */ u8 unk_0x332;
    /* 0x333 */ u8 pad_0x333[0x360 - 0x333];
    /* 0x360 */ s32 count;
    /* 0x364 */ s32 ids[1]; // actor ids, real length unknown
} UnkStruct_80121764;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

void fn_80121764(UnkStruct_80121764* self) {
    s32 i;

    if (self->unk_0x332 != 0) {
        for (i = 0; i < self->count; i++) {
            UnkActor_80121764* actor = fn_801F666C(fn_801F856C(), self->ids[i]);

            if (actor != NULL && actor->unk_0x1A0 == 'LIMT') {
                actor->unk_0x11C = 0;
                self->ids[i] = -1;
            }
        }
    }
}
