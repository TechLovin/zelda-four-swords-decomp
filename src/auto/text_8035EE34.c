// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

class UnkActor {
public:
    typedef void (UnkActor::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x244 - 0x238];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254[3]; /* x positions */
    /* 0x260 */ f32 unk_0x260;    /* y position */
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x1A4];
    /* 0x1A4 */ s32 unk_0x1A4; /* player index, negative if none */
};

extern "C" {
extern UnkActor::StateFunc lbl_804AD7F8[8];
extern UnkStruct_80529DEC lbl_80529DEC;
extern const f32 lbl_805429BC; /* 0.0f */

s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
}

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

extern "C" void fn_8035EE34(UnkActor* self) {
    if (self->unk_0x234 != 0) {
        self->unk_0x234--;
    }
    if (self->unk_0x244 != 0) {
        self->unk_0x244--;
    }
    (self->*lbl_804AD7F8[self->mState])();
    if (self->unk_0x264 >= 0) {
        s32 i;

        fn_80230498(0, &self->mPos, self->unk_0x250 + self->unk_0x248, 0xFF, -0x80, -0x80, 1);
        for (i = 0; i < 3; i++) {
            Vec3f pos;

            Vec3f_set(&pos, self->unk_0x254[i], self->unk_0x260, lbl_805429BC);
            fn_80230498(i + 1, &pos, self->unk_0x264 + self->unk_0x268, 0xFF, -0x80, -0x80, 1);
        }
    } else {
        s32 index = lbl_80529DEC.unk_0x1A4;
        s32 player = index;

        if (index < 0) {
            player = 0;
        }
        if (fn_8022F514(player)) {
            player = fn_8022F3DC(player);
        }
        fn_80230498(player, &self->mPos, self->unk_0x250 + self->unk_0x248, 0xFF, -0x80, -0x80, 1);
    }
}

#pragma exceptions reset
#pragma cplusplus reset
