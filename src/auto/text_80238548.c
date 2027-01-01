// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec2f mPos;
    /* 0x010 */ u8 unk_0x10[0xCAC - 0x10];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;
extern Vec2f lbl_804CF460; /* returned when there's no active player */

u8 fn_8022E438(s32 index, s32 other);
u8 fn_80240808(UnkPlayer* player); // has a leader
void fn_80248FF0(UnkPlayer* player);
void fn_80270D34(UnkPlayer* player, s32 amount);
u8 fn_802710C8(UnkPlayer* player, s32 index, s32 amount, const Vec2f* pos, s32 kind);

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

static inline const Vec2f* getPlayerPos(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (!isPlayerActive(index)) {
        return &lbl_804CF460;
    }
    return &lbl_8053AC90->unk_0x4[index]->mPos;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec2f_add(Vec2f* dst, const Vec2f* a, const Vec2f* b) {
    Vec2f_set(dst, a->x, a->y);
    dst->x += b->x;
    dst->y += b->y;
}

static inline void Vec2f_sub(Vec2f* dst, const Vec2f* a, const Vec2f* b) {
    Vec2f_set(dst, a->x, a->y);
    dst->x -= b->x;
    dst->y -= b->y;
}
