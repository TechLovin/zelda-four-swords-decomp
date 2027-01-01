// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) { copy(other); }

    Vec3f& operator=(const Vec3f& other) {
        copy(other);
        return *this;
    }
    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }
    Vec3f& operator-=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
    }
    Vec3f operator-(const Vec3f& other) const { return Vec3f(*this) -= other; }

    void copy(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }
    void setAll(f32 value) { x = y = z = value; }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

#define POS_HISTORY_COUNT 49

typedef struct UnkStruct_80251D50 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u8 unk_0xB4;
} UnkStruct_80251D50;

typedef struct UnkPlayer {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ Vec3f mPrevPos;
    /* 0x0020 */ Vec3f unk_0x20; /* mPrevPos of the frame before */
    /* 0x002C */ u8 unk_0x2C[0x38 - 0x2C];
    /* 0x0038 */ Vec3f mPosHistory[POS_HISTORY_COUNT];
    /* 0x0284 */ u8 unk_0x284[POS_HISTORY_COUNT]; /* unk_0xBF0->unk_0xB4 at each mPosHistory */
    /* 0x02B5 */ u8 unk_0x2B5[0x2D0 - 0x2B5];
    /* 0x02D0 */ Vec3f unk_0x2D0; /* added to mPos, then cleared */
    /* 0x02DC */ Vec3f unk_0x2DC; /* added to mPos, then cleared */
    /* 0x02E8 */ Vec3f unk_0x2E8; /* added to mPos, then cleared */
    /* 0x02F4 */ u8 unk_0x2F4[0x3B4 - 0x2F4];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ s32 mPrevLayer;
    /* 0x03BC */ u8 unk_0x3BC[0x3DC - 0x3BC];
    /* 0x03DC */ s32 unk_0x3DC;
    /* 0x03E0 */ u8 unk_0x3E0[0x3E4 - 0x3E0];
    /* 0x03E4 */ s32 unk_0x3E4;
    /* 0x03E8 */ u8 unk_0x3E8[0x435 - 0x3E8];
    /* 0x0435 */ u8 unk_0x435;
    /* 0x0436 */ u8 unk_0x436[0x454 - 0x436];
    /* 0x0454 */ u8 unk_0x454;
    /* 0x0455 */ u8 unk_0x455[0x457 - 0x455];
    /* 0x0457 */ u8 unk_0x457; /* go back to mPrevPos */
    /* 0x0458 */ u8 unk_0x458[0xBF0 - 0x458];
    /* 0x0BF0 */ UnkStruct_80251D50* unk_0xBF0;
    /* 0x0BF4 */ u8 unk_0xBF4[0xCE8 - 0xBF4];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0xD94 - 0xCE9];
    /* 0x0D94 */ s32 unk_0xD94;
    /* 0x0D98 */ u8 unk_0xD98[0xDA0 - 0xD98];
    /* 0x0DA0 */ s32 unk_0xDA0;
    /* 0x0DA4 */ u8 unk_0xDA4[0x1170 - 0xDA4];
    /* 0x1170 */ s32 unk_0x1170; /* timer */
    /* 0x1174 */ u8 unk_0x1174[0x11F4 - 0x1174];
    /* 0x11F4 */ s32 unk_0x11F4;
    /* 0x11F8 */ u8 unk_0x11F8[0x1216 - 0x11F8];
    /* 0x1216 */ u8 unk_0x1216;
} UnkPlayer;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

extern const f32 lbl_80540030;
extern const f32 lbl_80540034; /* 0.0f */

extern "C" f32 fn_80047090(const Vec3f& vec); /* PSVECMag */
extern "C" UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}
#pragma cplusplus reset
