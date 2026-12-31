// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} UnkRect;

typedef struct {
    /* 0x00 */ u8 unk_0x00[4]; /* per-player cooldown */
} UnkStruct_801EAB0C;

typedef struct {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ u32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x58];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x16C];
    /* 0x1DC */ UnkStruct_801EAB0C unk_0x1DC;
    /* 0x1E0 */ u8 unk_0x1E0[0x68];
    /* 0x248 */ s32 mState; /* set by fn_8020ED5C */
} UnkActor;

extern const f32 lbl_8053FA2C; /* 0.0f */

void fn_801CB538(u32 layer, const Vec3f* pos, s32 arg2, s32 arg3);
u8 fn_801EAC20(UnkStruct_801EAB0C* arg0, s32 index);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
void fn_8020ED5C(UnkActor* self, u32 state);
s32 fn_8023B6CC(s32 player);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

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

u8 fn_8020DDFC(UnkActor* self) {
    u8 result = FALSE;
    s32 i;

    if (self->mRect.right - self->mRect.left > lbl_8053FA2C && self->mRect.bottom - self->mRect.top > lbl_8053FA2C) {
        for (i = 0; i < 4; i++) {
            Vec3f effectPos;
            Vec2f hitPos;
            s32 type;

            if (i == fn_801F285C(self, &hitPos.x, &type, 1, i)) {
                fn_8023B6CC(i);
                if (fn_801EAC20(&self->unk_0x1DC, i)) {
                    result = TRUE;
                    Vec3f_set(&effectPos, hitPos.x, hitPos.y, lbl_8053FA2C);
                    fn_801CB538(self->mLayer, &effectPos, 0, 0);
                }
            }
        }
        if (result) {
            fn_801F0E34(self, 0x5007D, 0);
            if (isState3Or5Or6Or8(self)) {
                fn_8020ED5C(self, 4);
            }
        }
    }
    return result;
}
