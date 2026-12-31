// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802088B4 {
    /* 0x00 */ s32 unk_0x0; // actor id
    /* 0x04 */ u8 unk_0x4[0x20];
} UnkStruct_802088B4; /* size 0x24 */

typedef struct UnkActor_802088B4 {
    /* 0x000 */ u8 pad_0x0[0x248];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_80208244
    /* 0x24C */ u8 pad_0x24C[0x64];
    /* 0x2B0 */ UnkStruct_802088B4 unk_0x2B0[4];
} UnkActor_802088B4;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80208244(UnkActor_802088B4* self, s32 state);
void fn_80209D44(void* actor);

void fn_802088B4(UnkActor_802088B4* self) {
    s32 i;

    if (self->unk_0x248 != 5) {
        fn_80208244(self, 5);
    }

    for (i = 0; i < 4; i++) {
        void* actor = fn_801F666C(fn_801F856C(), self->unk_0x2B0[i].unk_0x0);

        if (actor != NULL) {
            fn_80209D44(actor);
        }
    }
}
