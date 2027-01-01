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
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
} UnkScene;

#pragma cplusplus on

struct TColor {
    TColor() {}
    TColor(const TColor& other) { *(u32*)&r = other.toUInt32(); }
    u32 toUInt32() const { return *(u32*)&r; }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

struct UnkStruct_801EBA14;
struct UnkStruct_801EB950;

extern "C" {
extern const f32 lbl_80542734; /* 96.0f */
extern const f32 lbl_80542738; /* 0.5f */
extern const f32 lbl_8054273C; /* 0.0f */
extern const f32 lbl_80542768; /* 64.0f */
extern const f32 lbl_8054276C; /* 100.0f */
extern const f32 lbl_80542770; /* 90.0f */
extern const f32 lbl_80542774; /* 20.0f */
extern const f32 lbl_80542778; /* 0.4f */
extern const f32 lbl_8054277C; /* 60.0f */
extern const f32 lbl_80542780; /* -2.0f */

void fn_801EBA14(UnkStruct_801EBA14* self);
void fn_801EB710(UnkStruct_801EB950* self, s32 layer, const Vec3f* pos);
TColor fn_8018330C();
UnkScene* fn_802D6A9C(void);
}

/* parameters of the effect ring */
struct UnkStruct_801EBA14 {
    UnkStruct_801EBA14() { fn_801EBA14(this); }

    void set(const UnkStruct_801EBA14& other) {
        unk_0x00 = other.unk_0x00;
        unk_0x04 = other.unk_0x04;
        unk_0x08 = other.unk_0x08;
        unk_0x0C = other.unk_0x0C;
        unk_0x10 = other.unk_0x10;
        unk_0x14 = other.unk_0x14;
        unk_0x18 = other.unk_0x18;
        unk_0x1C = other.unk_0x1C;
        unk_0x20 = other.unk_0x20;
        unk_0x24 = other.unk_0x24;
    }

    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ f32 unk_0x1C;
    /* 0x20 */ f32 unk_0x20;
    /* 0x24 */ s16 unk_0x24;
}; // size 0x28

/* ring of seven effects around a center one, constructed by fn_801EB950 */
struct UnkStruct_801EB950 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ UnkStruct_801EBA14 mParams;
    /* 0x34 */ void* mEffects[7];
    /* 0x50 */ void* mCenterEffect;
    /* 0x54 */ f32 mAlpha;
    /* 0x58 */ f32 mTargetAlpha;
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5E */ s16 mAngle;
}; // size 0x60

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ f32 unk_0x03C;
    /* 0x040 */ u8 unk_0x040[0x230 - 0x40];
    /* 0x230 */ UnkStruct_801EB950 mEffectRing;
    /* 0x290 */ Vec2f mCenter;
    /* 0x298 */ Vec2f mSize;
    /* 0x2A0 */ Vec2f unk_0x2A0;
    /* 0x2A8 */ UnkBox mBox;
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ s32 unk_0x2C8;
    /* 0x2CC */ s16 unk_0x2CC;
    /* 0x2CE */ s16 unk_0x2CE;
    /* 0x2D0 */ s16 unk_0x2D0;
    /* 0x2D4 */ u32 mColor; // RGBA8
    /* 0x2D8 */ f32 mRed;
    /* 0x2DC */ f32 mGreen;
    /* 0x2E0 */ f32 mBlue;
    /* 0x2E4 */ f32 mAlpha;
    /* 0x2E8 */ f32 mRedStep;
    /* 0x2EC */ f32 mGreenStep;
    /* 0x2F0 */ f32 mBlueStep;
    /* 0x2F4 */ f32 unk_0x2F4;
    /* 0x2F8 */ u8 unk_0x2F8;
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803545A4(UnkActor* self) {
    UnkStruct_801EBA14 params;

    self->mBox = fn_802D6A9C()->unk_0xCC;
    self->mPos.x = lbl_80542768 + self->mBox.right;
    self->mPos.y = (self->mBox.top + self->mBox.bottom) * lbl_80542738 + lbl_80542734;
    self->mPos.z = lbl_8054276C;

    params.unk_0x00 = 1;
    params.unk_0x04 = 1;
    params.unk_0x08 = lbl_8054276C;
    params.unk_0x0C = lbl_80542770;
    params.unk_0x10 = lbl_80542774;
    self->mEffectRing.mParams.set(params);
    fn_801EB710(&self->mEffectRing, 0, &self->mPos);

    self->unk_0x2C8 = 0;
    self->unk_0x2BC = 0;
    self->unk_0x2C0 = 0;
    self->unk_0x2F4 = lbl_8054273C;
    self->mCenter.x = lbl_80542738 * (self->mBox.left - self->mBox.right) + self->mBox.right;
    self->mCenter.y = lbl_80542738 * (self->mBox.top - self->mBox.bottom) + self->mBox.bottom;
    self->mCenter.y += lbl_80542734;
    self->unk_0x2A0.x = self->unk_0x2A0.y = lbl_8054273C;
    self->mSize.x = self->mBox.right - self->mBox.left - lbl_80542734;
    self->mSize.y = self->mBox.bottom - self->mBox.top - lbl_80542734;
    self->unk_0x2C4 = 0;
    self->unk_0x2CC = self->unk_0x2CE = 0;
    self->unk_0x2D0 = 0;
    self->unk_0x2F8 = 1;

    self->mColor = fn_8018330C().toUInt32();
    self->mRed = (self->mColor >> 24) & 0xFF;
    self->mGreen = (self->mColor >> 16) & 0xFF;
    self->mBlue = (self->mColor >> 8) & 0xFF;
    self->mAlpha = self->mColor & 0xFF;
    self->mRedStep = -(lbl_80542778 * self->mRed) / lbl_8054277C;
    self->mGreenStep = -(lbl_80542778 * self->mGreen) / lbl_8054277C;
    self->mBlueStep = -(lbl_80542778 * self->mBlue) / lbl_8054277C;
    self->unk_0x03C = lbl_80542780;
    self->unk_0x2B8 = 0;
}
#pragma cplusplus reset
