// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
};

/* Class and method names follow JSystem (inferred) */
struct JPABaseEmitter {
    void becomeInvalidEmitter() {
        mStatus |= 1;
        unk_0x24 = 1;
    }

    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;
};

/* Same object as UnkObject_801134DC (text_801134DC.c) */
struct UnkObject_801134DC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u8 unk_0x230;
    /* 0x234 */ s32 mType; // 0 - 5
    /* 0x238 */ s32 mState;
    /* 0x23C */ u8 unk_0x23C[0x260 - 0x23C];
    /* 0x260 */ AnimPlayer mAnim;
    /* 0x298 */ JPABaseEmitter* mEmitters[3];
};

extern "C" {
extern const f32 lbl_8053C628; // 0.0f
extern const f32 lbl_8053C644; // 1.0f
extern const f32 lbl_8053C648; // -16.0f

u16 fn_801123C8(s32 effect, s32 type); // effect id for a type
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                            f32 scale);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
}
#pragma cplusplus reset
