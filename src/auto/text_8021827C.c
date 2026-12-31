// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x48];
    /* 0x060 */ UnkBox unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x1D8];
    /* 0x248 */ s32 unk_0x248;
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FC40;

void fn_801CE010(UnkActor* self, Vec3f* result);
UnkScene* fn_802D6A9C(void);
u8 fn_8030C210(void* self, Vec3f* pos);

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    } else {
        return &scene->unk_0xDC;
    }
}

static inline u8 isInsideX(const UnkBox* box, f32 left, f32 right) {
    u8 isInside = FALSE;

    if (box->left < left && right < box->right) {
        isInside = TRUE;
    }
    return isInside;
}

void fn_8021827C(UnkActor* self) {
    if (self->unk_0x248 != 0) {
        const UnkBox* box = getLayerBox(self->mLayer);

        if (box->top < self->mPos.y && self->mPos.y < box->bottom) {
            f32 right = self->mPos.x;
            f32 offsetLeft;
            f32 offsetRight;
            f32 left;

            offsetRight = self->unk_0x060.right;
            offsetLeft = self->unk_0x060.left;
            left = right;
            if (offsetRight - offsetLeft > lbl_8053FC40) {
                left = right + offsetLeft;
                right += offsetRight;
            }
            if (isInsideX(box, left, right)) {
                Vec3f pos;

                fn_801CE010(self, &pos);
                fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
            }
        }
    }
}
