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
    /* 0x00 */ u8 unk_0x00[4]; // per-player cooldown
} UnkStruct_801EAB0C;

typedef struct {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ u32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x48];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x16C];
    /* 0x1DC */ UnkStruct_801EAB0C unk_0x1DC;
} UnkActor;

extern const f32 lbl_8053EFC4; // 0.0f

void fn_801CB538(u32 layer, const Vec3f* pos, s32 arg2, s32 arg3);
u8 fn_801EAC20(UnkStruct_801EAB0C* arg0, s32 index);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
void fn_802379E4(s32 player, const Vec3f* pos);
s32 fn_8023B6CC(s32 player);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

u8 fn_801CEBD0(UnkActor* self) {
    u8 result = FALSE;
    s32 i;

    if (self->mRect.right - self->mRect.left > lbl_8053EFC4 && self->mRect.bottom - self->mRect.top > lbl_8053EFC4) {
        for (i = 0; i < 4; i++) {
            Vec3f effectPos;
            Vec2f hitPos;
            s32 type;

            if (i == fn_801F285C(self, &hitPos.x, &type, 0, i)) {
                fn_8023B6CC(i);
                fn_802379E4(i, &self->mPos);
                if (type == 1 && fn_801EAC20(&self->unk_0x1DC, i)) {
                    Vec3f_set(&effectPos, hitPos.x, hitPos.y, lbl_8053EFC4);
                    fn_801CB538(self->mLayer, &effectPos, 0, 0);
                    result = TRUE;
                }
            }
        }
        if (result) {
            fn_801F0E34(self, 0x400D1, 0);
        }
    }
    return result;
}
