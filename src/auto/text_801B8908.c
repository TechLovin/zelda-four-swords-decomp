// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xBC];
    /* 0x0D4 */ u8 unk_0x0D4;
    /* 0x0D5 */ u8 unk_0x0D5[0x15B];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_801B91A8
    /* 0x24C */ u8 unk_0x24C[0x5C];
    /* 0x2A8 */ s32 unk_0x2A8;
} UnkActor;

extern s32 lbl_8053A100;
extern const f32 lbl_8053EB20;

void fn_801B91A8(UnkActor* self, s32 state);

/* flag 0x4000 limits the actor to the id in lbl_8053A100 */
static inline u8 UnkActor_isActive(UnkActor* self) {
    u8 result = FALSE;

    if (self->unk_0x230 & 0x4000) {
        if (self->unk_0x2A8 == lbl_8053A100) {
            result = TRUE;
        }
    } else {
        result = TRUE;
    }
    return result;
}

void fn_801B8908(UnkActor* self) {
    if (self->unk_0x0D4 == 1) {
        if (UnkActor_isActive(self) && self->mPos.z <= lbl_8053EB20) {
            switch (self->unk_0x248) {
                case 0:
                    fn_801B91A8(self, 1);
                    break;
                case 2:
                case 3:
                case 5:
                    fn_801B91A8(self, 4);
                    break;
                case 1:
                case 4:
                    break;
            }
        }
        self->unk_0x0D4 = 0;
    }
}
