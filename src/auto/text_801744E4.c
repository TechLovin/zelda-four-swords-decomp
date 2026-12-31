// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkActor_801744E4 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 mState;
    /* 0x094 */ u8 unk_0x094[0x108 - 0x094];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x11C - 0x10C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ s32 unk_0x238; /* actor id, -1 if none */
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x250 - 0x244];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x264 - 0x254];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x288 - 0x268];
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ u8 unk_0x28C[0x2A5 - 0x28C];
    /* 0x2A5 */ u8 unk_0x2A5;
} UnkActor_801744E4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;

void fn_801F0E34(UnkActor_801744E4* actor, u32 soundId, s32 arg2);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);

#pragma exceptions on

void fn_801744E4(UnkActor_801744E4* self) {
    s32 state;

    if (self->mState == 2 || self->mState == 3) {
        self->mState += 2;
        self->unk_0x240 = 0;
        self->unk_0x264 = 0;
        self->unk_0x250 = 20;
        if (self->unk_0x23C == 0 && lbl_8053AAF8->unk_0x7F == 1) {
            fn_80458FF0(lbl_8053AF80, 0x01000021, 0, 0);
        }
        self->unk_0x288 = 2;
        if (self->unk_0x2A5 == 1) {
            fn_801F0E34(self, 0x5001F, 0);
        }
        self->unk_0x230 = 2;
    }

    state = (u8)self->mState;
    if (state != 7 && state != 8 && self->unk_0x108 <= 0) {
        s32 id = self->unk_0x238;

        if (id >= 0) {
            UnkActor_801744E4* actor = fn_801F666C(fn_801F856C(), id);

            if (actor != NULL) {
                actor->unk_0x11C = 0;
            }
        }
        self->unk_0x238 = -1;
    }
}
