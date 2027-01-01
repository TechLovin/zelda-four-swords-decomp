// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum += b;
    return sum;
}

struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x14[0xCAC - 0x14];
    /* 0xCAC */ u8 unk_0xCAC;
};

struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
};

extern "C" {
extern UnkPlayerManager* lbl_8053AC90;
extern Vec3f lbl_804CF460; /* returned when there's no active player */

Vec3f* fn_8024E018(UnkPlayer* player); /* offset of the drawn position */
s32 fn_80252F74(UnkPlayer* player);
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

static inline Vec3f* getPlayerPos(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return (Vec3f*)&lbl_804CF460;
    }
    if (!isPlayerActive(index)) {
        return (Vec3f*)&lbl_804CF460;
    }
    return &lbl_8053AC90->unk_0x4[index]->mPos;
}

static inline Vec3f* getPlayerOffset(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return (Vec3f*)&lbl_804CF460;
    }
    if (!isPlayerActive(index)) {
        return (Vec3f*)&lbl_804CF460;
    }
    return fn_8024E018(lbl_8053AC90->unk_0x4[index]);
}

static inline s32 getPlayerScrollX(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80252F74(lbl_8053AC90->unk_0x4[index]);
}

/* x on the screen of a player, 0x180 if it's off the screen */
static inline u16 getScreenX(const Vec3f& pos, s32 screenIndex) {
    s32 x;

    if (lbl_8053AC90 == NULL) {
        return 0x180;
    }
    if (!isPlayerActive(screenIndex)) {
        return 0x180;
    }
    x = (s32)pos.x - getPlayerScrollX(screenIndex);
    if (x >= -0x40 && x < 0x140) {
        return x;
    }
    return 0x180;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" u16 fn_8023DAF4(s32 playerIndex, s32 screenIndex) {
    if (lbl_8053AC90 == NULL) {
        return 0x180;
    }
    if (!isPlayerActive(playerIndex)) {
        return 0x180;
    }
    if (!isPlayerActive(screenIndex)) {
        return 0x180;
    }
    return getScreenX(*getPlayerPos(playerIndex) + *getPlayerOffset(playerIndex), screenIndex);
}
#pragma cplusplus reset
