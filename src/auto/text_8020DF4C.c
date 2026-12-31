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
    /* 0x070 */ u8 unk_0x70[0x130];
    /* 0x1A0 */ u32 unk_0x1A0; /* four-character code */
    /* 0x1A4 */ u8 unk_0x1A4[0xA4];
    /* 0x248 */ s32 mState; /* set by fn_8020ED5C */
} UnkActor;

extern const f32 lbl_8053FA2C; /* 0.0f */

/* excludeIds is a list ending with 'NULL' */
u8 fn_801F2DB4(UnkActor* self, u32 id, u32 excludeId, u32* excludeIds);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_8020ED5C(UnkActor* self, u32 state);

static inline u8 isState3Or5Or6Or8(UnkActor* self) {
    u8 result = FALSE;

    switch (self->mState) {
        case 3:
        case 5:
        case 6:
        case 8:
            result = TRUE;
            break;
    }
    return result;
}

u8 fn_8020DF4C(UnkActor* self) {
    u8 result = FALSE;

    if (self->unk_0x68 - self->unk_0x60 > lbl_8053FA2C && self->unk_0x6C - self->unk_0x64 > lbl_8053FA2C) {
        result = fn_801F2DB4(self, self->unk_0x1A0, 'NULL', NULL);
        if (result) {
            fn_801F0E34(self, 0x5007D, 0);
            if (isState3Or5Or6Or8(self)) {
                fn_8020ED5C(self, 4);
            }
        }
    }
    return result;
}
