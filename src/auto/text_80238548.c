// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Vec2f {
    Vec2f(const Vec2f& other) {
        x = other.x;
        y = other.y;
    }
    Vec2f(const Vec3f& other) {
        x = other.x;
        y = other.y;
    }
    // a - b
    Vec2f(const Vec2f& a, const Vec3f& b) {
        x = a.x;
        y = a.y;
        x -= b.x;
        y -= b.y;
    }

    Vec2f& operator+=(const Vec2f& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    Vec2f& operator-=(const Vec3f& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

static inline Vec2f operator+(const Vec3f& a, const Vec2f& b) {
    Vec2f sum(a);

    sum += b;
    return sum;
}

static inline Vec2f operator-(const Vec2f& a, const Vec3f& b) {
    Vec2f difference(a);

    difference -= b;
    return difference;
}

struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x14[0xCAC - 0x14];
    /* 0xCAC */ u8 unk_0xCAC;
};

struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
};

extern "C" {
extern UnkPlayerManager* lbl_8053AC90;
extern Vec3f lbl_804CF460; /* returned when there's no active player */

u8 fn_8022E438(s32 index, s32 other);
u8 fn_80240808(UnkPlayer* player); // has a leader
void fn_80248FF0(UnkPlayer* player);
void fn_80270D34(UnkPlayer* player, s32 amount);
u8 fn_802710C8(UnkPlayer* player, s32 index, s32 amount, const Vec2f& pos, s32 kind);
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

#pragma cplusplus on
extern "C" u8 fn_80238548(s32 index, s32 amount, const Vec2f& hitPos, s32 kind) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }

    BOOL result = FALSE;
    for (s32 i = 0; i < 4; i++) {
        if (fn_8022E438(i, index)) {
            if (fn_802710C8(lbl_8053AC90->unk_0x4[i], index, amount,
                            getPlayerPos(i) + (Vec2f(hitPos) -= getPlayerPos(index)), kind)) {
                fn_80248FF0(lbl_8053AC90->unk_0x4[i]);
                if (i == index) {
                    result = TRUE;
                }
            }
        }
    }
    for (s32 j = 0; j < 4; j++) {
        if (hasLeader(j)) {
            fn_80270D34(lbl_8053AC90->unk_0x4[j], amount);
        }
    }
    return result;
}
#pragma cplusplus reset
