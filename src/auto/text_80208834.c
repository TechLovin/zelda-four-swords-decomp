// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80208834 {
    /* 0x00 */ s32 unk_0x0; // actor id
    /* 0x04 */ u8 pad_0x4[0x4];
    /* 0x08 */ s32 unk_0x8; // attacker
    /* 0x0C */ s32 unk_0xC; // damage
    /* 0x10 */ f32 unk_0x10[3]; // position
    /* 0x1C */ s32 unk_0x1C; // type
    /* 0x20 */ u8 pad_0x20[0x4];
} UnkStruct_80208834; /* size 0x24 */

typedef struct UnkActor_80208834 {
    /* 0x000 */ u8 pad_0x0[0x248];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_80208244
    /* 0x24C */ u8 pad_0x24C[0x64];
    /* 0x2B0 */ UnkStruct_80208834 unk_0x2B0[4];
} UnkActor_80208834;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80208244(UnkActor_80208834* self, s32 state);
void fn_80209CA4(void* actor, s32 attacker, s32 damage, f32* pos, s32 type);

void fn_80208834(UnkActor_80208834* self) {
    s32 i;

    if (self->unk_0x248 != 7) {
        fn_80208244(self, 7);
    }

    for (i = 0; i < 4; i++) {
        void* actor = fn_801F666C(fn_801F856C(), self->unk_0x2B0[i].unk_0x0);

        if (actor != NULL) {
            fn_80209CA4(actor, self->unk_0x2B0[i].unk_0x8, self->unk_0x2B0[i].unk_0xC, self->unk_0x2B0[i].unk_0x10,
                        self->unk_0x2B0[i].unk_0x1C);
        }
    }
}
