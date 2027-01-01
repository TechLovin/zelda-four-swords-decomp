// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef enum UnkMode {
    UNK_MODE_7 = 7,
    UNK_MODE_8 = 8,
    UNK_MODE_9 = 9,
    UNK_MODE_A = 0xA,
    UNK_MODE_B = 0xB,
    UNK_MODE_C = 0xC,
    UNK_MODE_16 = 0x16
} UnkMode;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ UnkMode unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x2F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x14];
    /* 0x94 */ u8 unk_0x94;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8013C628 {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 mPlayer;
    /* 0x8 */ s32 mState;
    /* 0xC */ s32 mTimer;
} UnkStruct_8013C628;

typedef struct UnkArg_8013C628 {
    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ u32 mFlags;
} UnkArg_8013C628;

#pragma cplusplus on
extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
}

static inline bool isRemapMode7F(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B)
               ? true
               : false;
}

static inline bool isRemapMode(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B ||
            self->unk_0x4C == UNK_MODE_C)
               ? true
               : false;
}

static inline bool isRemapped(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return isRemapMode7F(lbl_8053AAF8);
    }
    return isRemapMode(lbl_8053AAF8);
}

static inline void updateEffect(UnkStruct_8013C628* self) {
    if (lbl_8053AAF8->unk_0x4C == UNK_MODE_C) {
        return;
    }
    if (lbl_8053AAF8->unk_0x94) {
        return;
    }

    self->mTimer++;
    switch (self->mState) {
        case 0:
            if (self->mTimer >= 8) {
                self->mTimer = 0;
                fn_801F9484(fn_801F856C(), 'PEFF', fn_8023DE58(self->mPlayer), fn_8023E724(self->mPlayer),
                            self->mPlayer & 3, -1, self->mPlayer);
            }
            break;
        case 1:
            if (self->mTimer >= 8) {
                self->mTimer = 0;
                fn_801F9484(fn_801F856C(), 'PEFF', fn_8023DE58(self->mPlayer), fn_8023E724(self->mPlayer),
                            (self->mPlayer & 3) | 0x30, -1, self->mPlayer);
            }
            break;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8013C628(UnkStruct_8013C628* self, UnkArg_8013C628* arg1) {
    if (arg1->mFlags & 1) {
        return;
    }
    if (isRemapped()) {
        if (lbl_8053AAF8->unk_0x4C == UNK_MODE_C) {
            return;
        }
        if (!lbl_8053AAF8->unk_0x94) {
            s32 player;
            self->mTimer++;
            switch (self->mState) {
                case 0:
                    if (self->mTimer < 8) {
                        return;
                    }
                    self->mTimer = 0;
                    player = self->mPlayer;
                    fn_801F9484(fn_801F856C(), 'PEFF', fn_8023DE58(self->mPlayer), fn_8023E724(player), player & 3, -1,
                                player);
                    return;
                case 1:
                    if (self->mTimer < 8) {
                        return;
                    }
                    self->mTimer = 0;
                    player = self->mPlayer;
                    fn_801F9484(fn_801F856C(), 'PEFF', fn_8023DE58(self->mPlayer), fn_8023E724(player),
                                (player & 3) | 0x30, -1, player);
                    return;
            }
        }
    }
}
#pragma cplusplus reset
