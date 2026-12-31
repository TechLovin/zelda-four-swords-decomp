// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkColor {
    u8 r, g, b, a;
} UnkColor;

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0xB8];
    /* 0xB8 */ UnkColor unk_0xB8;
} UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 unk_0x230;
} UnkActor;

typedef struct UnkStruct_8053AB10_2C {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ UnkColor unk_0x04;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053EB70;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801B9DD4(UnkActor* self, s32 state);
void fn_801F4F28(UnkActor* self);

static inline void UnkColor_setRGB(UnkColor* color, u8 r, u8 g, u8 b) {
    color->r = r;
    color->g = g;
    color->b = b;
}

void fn_801B99C0(UnkActor* self) {
    if (self->unk_0x230 & 0x4000) {
        UnkEffect* effect;

        fn_801F4F28(self);
        effect = fn_8013CC50(self->mLayer, &self->mPos, 0x32B, 1, 1, NULL, NULL, 1, lbl_8053EB70);
        if (effect != NULL) {
            UnkColor color = lbl_8053AB10->unk_0x2C->unk_0x04;
            UnkColor_setRGB(&effect->unk_0xB8, color.r, color.g, color.b);
        }
    } else {
        fn_801B9DD4(self, 3);
    }
}
