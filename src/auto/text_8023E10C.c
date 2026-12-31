/* Functions from 0x8023E10C to 0x8023E3B8, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xCAC];
    /* 0xCAC */ u8 unk_0xCAC;
    /* 0xCB0 */ Vec3f unk_0xCB0;
    /* 0xCBC */ u8 unk_0xCBC[0xC];
    /* 0xCC8 */ Vec3f unk_0xCC8;
    /* 0xCD4 */ Vec3f unk_0xCD4;
    /* 0xCE0 */ s32 unk_0xCE0;
    /* 0xCE4 */ s32 unk_0xCE4;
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

s32 fn_8023E10C(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return isPlayerActive(index) ? lbl_8053AC90->unk_0x4[index]->unk_0xCE4 : 0;
}

s32 fn_8023E190(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return isPlayerActive(index) ? lbl_8053AC90->unk_0x4[index]->unk_0xCE0 : 0;
}

Vec3f* fn_8023E214(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (isPlayerActive(index)) {
        return &lbl_8053AC90->unk_0x4[index]->unk_0xCD4;
    }
    return &lbl_804CF460;
}

Vec3f* fn_8023E2A0(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (isPlayerActive(index)) {
        return &lbl_8053AC90->unk_0x4[index]->unk_0xCC8;
    }
    return &lbl_804CF460;
}

Vec3f* fn_8023E32C(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (isPlayerActive(index)) {
        return &lbl_8053AC90->unk_0x4[index]->unk_0xCB0;
    }
    return &lbl_804CF460;
}

