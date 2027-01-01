// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
};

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
