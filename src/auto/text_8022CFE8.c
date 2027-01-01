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
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f diff(a);

    diff -= b;
    return diff;
}

struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x14[0xCAC - 0x14];
    /* 0xCAC */ u8 unk_0xCAC;
}; // size unknown here

struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
}; // size unknown here

extern "C" {
extern UnkPlayerManager* lbl_8053AC90;
extern Vec3f lbl_804CF460;     /* returned when there's no active player */
extern const f32 lbl_80540008; /* 0.0f */

f32 fn_80047090(const Vec3f& vec); /* PSVECMag */
u8 fn_8022E438(s32 index, s32 otherIndex);
u8 fn_80240808(UnkPlayer* player); // has a leader
u8 fn_80241380(UnkPlayer* player);
void fn_8027FA08(UnkPlayer* player, Vec3f* pos); /* where the player should go */
}

static inline u8 isPlayerActive(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= 4) {
        return 0;
    }
    if (lbl_8053AC90->unk_0x4[index] == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x4[index]->unk_0xCAC;
}

static inline u8 hasLeader(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80240808(lbl_8053AC90->unk_0x4[index]);
}

static inline u8 callPlayer_80241380(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80241380(lbl_8053AC90->unk_0x4[index]);
}

static inline const Vec3f& getPlayerPos(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return lbl_804CF460;
    }
    if (!isPlayerActive(index)) {
        return lbl_804CF460;
    }
    return lbl_8053AC90->unk_0x4[index]->mPos;
}
#pragma cplusplus reset
