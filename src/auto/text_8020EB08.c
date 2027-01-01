// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator-=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f diff(a);

    diff -= b;
    return diff;
}

class JPABaseEmitter;

struct UnkActor_8020EB08 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x2B0 - 0x24C];
    /* 0x2B0 */ JPABaseEmitter* mEmitter;
    /* 0x2B4 */ u8 unk_0x2B4[0x2B8 - 0x2B4];
    /* 0x2B8 */ s32 mPlayer;      // player it holds or follows, -1 if none
    /* 0x2BC */ s32 mPlayerTimer; // frames since mPlayer changed
    /* 0x2C0 */ s32 unk_0x2C0;    // another player index, -1 if none
};

extern "C" {
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
BOOL fn_801CD8E4(f32* value, f32 target, f32 ratio, f32 threshold);
s32 fn_801D05F8(UnkActor_8020EB08* actor, Vec3f* pos, f32 range); /* player in range, -1 if none */
u8 fn_8022DD74(s32 player);
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u16 fn_8023CBC0(s32 player);
void fn_8023DFF4(s32 player, const Vec3f& offset);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_8020EB08(UnkActor_8020EB08* self);
}

static inline u8 UnkActor_isHoldingPlayer(const UnkActor_8020EB08* self) {
    switch (self->mState) {
    case 5:
    case 6:
    case 7:
        return TRUE;
    }
    return FALSE;
}

static inline void UnkActor_setPlayer(UnkActor_8020EB08* self, s32 player) {
    self->mPlayer = player;
    self->mPlayerTimer = 0;
}
