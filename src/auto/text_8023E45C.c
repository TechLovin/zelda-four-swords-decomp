/* Functions from 0x8023E45C to 0x8023E7B0, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ Vec3f unk_0x14;
    /* 0x020 */ u8 unk_0x20[0xC];
    /* 0x02C */ Vec3f unk_0x2C; /* set together with mPos */
    /* 0x038 */ Vec3f unk_0x38[49];
    /* 0x284 */ u8 unk_0x284[0x40];
    /* 0x2C4 */ Vec3f unk_0x2C4;
    /* 0x2D0 */ u8 unk_0x2D0[0x9DC];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;
extern Vec3f lbl_804CF460; /* returned when there's no active player */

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

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline void UnkPlayer_setPos(UnkPlayer* self, const Vec3f* pos) {
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    Vec3f_set(&self->mPos, x, y, z);
    Vec3f_set(&self->unk_0x2C, x, y, z);
}

static inline void setPlayerPos(UnkPlayer* player, f32 x, f32 y, f32 z) {
    Vec3f_set(&player->mPos, x, y, z);
    Vec3f_set(&player->unk_0x2C, x, y, z);
}

u8 fn_8023E45C(s32 index, s32 arg1) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (isPlayerActive(index)) {
        return lbl_8053AC90->unk_0x4[index]->unk_0x284[arg1];
    }
    return 0;
}

Vec3f* fn_8023E4E4(s32 index, s32 arg1) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (isPlayerActive(index)) {
        return &lbl_8053AC90->unk_0x4[index]->unk_0x38[arg1];
    }
    return &lbl_804CF460;
}

Vec3f* fn_8023E578(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (isPlayerActive(index)) {
        return &lbl_8053AC90->unk_0x4[index]->unk_0x14;
    }
    return &lbl_804CF460;
}

Vec3f* fn_8023E604(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (isPlayerActive(index)) {
        return &lbl_8053AC90->unk_0x4[index]->unk_0x2C4;
    }
    return &lbl_804CF460;
}

void fn_8023E690(s32 index, Vec3f* pos) {
    if (lbl_8053AC90 != NULL && isPlayerActive(index)) {
        UnkPlayer* player = lbl_8053AC90->unk_0x4[index];
        f32 x = pos->x;
        f32 y = pos->y;
        f32 z = pos->z;

        setPlayerPos(player, x, y, z);
    }
}

Vec3f* fn_8023E724(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (isPlayerActive(index)) {
        return &lbl_8053AC90->unk_0x4[index]->mPos;
    }
    return &lbl_804CF460;
}

