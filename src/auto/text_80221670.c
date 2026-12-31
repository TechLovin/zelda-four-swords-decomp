// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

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
    /* 0xCC */ UnkBox unk_0xCC;
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x290];
    /* 0x2A8 */ s32 mDirection;
    /* 0x2AC */ u8 unk_0x2AC[0x4];
    /* 0x2B0 */ Vec2f unk_0x2B0;
} UnkActor;

extern const f32 lbl_8053FE88;

UnkScene* fn_802D6A9C(void);
u16 fn_801F6874(s32 direction); /* direction to angle */
/* where the line from pos along angle leaves the box, pushed out by margin */
void fn_801CBB98(const UnkBox* box, const Vec3f* pos, s16 angle, Vec2f* result, f32 margin);

static inline const UnkBox* UnkScene_getLayerBox(const UnkScene* self, s32 layer) {
    return layer < 8 ? &self->unk_0xCC : &self->unk_0xDC;
}

void fn_80221670(UnkActor* self) {
    const Vec3f* pos = &self->mPos;
    s32 layer = self->mLayer;
    UnkScene* scene = fn_802D6A9C();
    const UnkBox* box;

    if (layer < 8) {
        box = &scene->unk_0xCC;
    } else {
        box = &scene->unk_0xDC;
    }
    fn_801CBB98(box, pos, fn_801F6874(self->mDirection), &self->unk_0x2B0, lbl_8053FE88);
}
