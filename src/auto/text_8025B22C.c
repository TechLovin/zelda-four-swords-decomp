// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mId;
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3E8 - 0x3B8];
    /* 0x3E8 */ s32 mDirection;
    /* 0x3EC */ u8 unk_0x3EC[0x3FA - 0x3EC];
    /* 0x3FA */ u8 mAnimTimer;
    /* 0x3FB */ u8 mAnimFrame;
    /* 0x3FC */ u8 unk_0x3FC[0xB18 - 0x3FC];
    /* 0xB18 */ s32 mBoomerangId;
} UnkPlayer;

s32 fn_802415CC(UnkPlayer* self);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80251AEC(UnkPlayer* self, s32 arg1);
void fn_80268B3C(UnkPlayer* self);

static inline s32 throwBoomerang(UnkPlayer* self, s32 flags) {
    s32 id = self->mId;
    return fn_801F9484(fn_801F856C(), 'BOME', self->mLayer, &self->mPos,
                       ((self->mDirection & 7) << 4) | (id & 3) | flags, -1, id);
}

void fn_8025B22C(UnkPlayer* self) {
    if (self->mAnimTimer < 2) {
        self->mAnimFrame = 0;
    } else if (self->mAnimTimer < 4) {
        self->mAnimFrame = 1;
    } else if (self->mAnimTimer < 6) {
        self->mAnimFrame = 2;
    } else {
        self->mAnimFrame = 3;
    }

    if (self->mAnimTimer == 6) {
        if (fn_802415CC(self) >= 2) {
            s32 id = self->mId;
            self->mBoomerangId = fn_801F9484(fn_801F856C(), 'BOME', self->mLayer, &self->mPos,
                                             (id & 3) | ((self->mDirection & 7) << 4) | 0x100, -1, id);
        } else {
            s32 id = self->mId;
            self->mBoomerangId = fn_801F9484(fn_801F856C(), 'BOME', self->mLayer, &self->mPos,
                                             (id & 3) | ((self->mDirection & 7) << 4), -1, id);
        }
    } else if (self->mAnimTimer == 16) {
        fn_80251AEC(self, 0);
    }
    self->mAnimTimer++;
    fn_80268B3C(self);
}
