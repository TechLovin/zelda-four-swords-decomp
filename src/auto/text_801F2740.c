// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x60 */ UnkRect unk_0x60;
} UnkActor;

extern const f32 lbl_8053F748; // 32.0f

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

UnkScene* fn_802D6A9C(void);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8022D75C(s32 index);
u8 fn_8022E438(s32 index, s32 otherIndex);
u8 fn_8023B190(s32 index, const UnkRect* rect, s32 layer);

s32 fn_801F2740(UnkActor* self, s32 player) {
    s32 layer;
    u8 mask = 0;
    s32 i;
    UnkRect rect;

    UnkRect_set(&rect, self->unk_0x60.left + self->mPos.x, self->unk_0x60.top + self->mPos.y - self->mPos.z,
                self->unk_0x60.right + self->mPos.x, self->unk_0x60.bottom + self->mPos.y - self->mPos.z);

    for (i = 0; i < 4; i++) {
        if (i != player) {
            layer = self->mLayer;
            if ((UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0 ||
                 !(__fabsf(self->mPos.z - fn_8023E724(i)->z) > lbl_8053F748)) &&
                !fn_8022E438(i, player) && !fn_8022D75C(i) && fn_8023B190(i, &rect, self->mLayer)) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}
#pragma cplusplus reset
