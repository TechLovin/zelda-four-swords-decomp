// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x54];
    /* 0x0C4 */ u8 unk_0xC4;
    /* 0x0C5 */ u8 unk_0xC5[0x183];
    /* 0x248 */ s32 unk_0x248; /* state, set by fn_80205E0C */
} UnkActor;

extern const f32 lbl_8053F8AC;

/* excludeIds is a list ending with 'NULL' */
u8 fn_801F2DB4(UnkActor* self, u32 id, u32 excludeId, u32* excludeIds);
void fn_80205E0C(UnkActor* self, s32 state);

u8 fn_80207004(UnkActor* self) {
    u8 result = 0;

    if (!self->unk_0xC4 && self->unk_0x248 != 3 && self->unk_0x248 != 4 &&
        self->unk_0x68 - self->unk_0x60 > lbl_8053F8AC && self->unk_0x6C - self->unk_0x64 > lbl_8053F8AC) {
        result = fn_801F2DB4(self, 'NULL', 'NULL', NULL);
        if (result) {
            fn_80205E0C(self, 7);
        }
    }
    return result;
}
