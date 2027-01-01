// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x14[0x3DC - 0x14];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0xCAC - 0x3E0];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer; // size unknown here

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager; // size unknown here

extern UnkPlayerManager* lbl_8053AC90;
extern Vec3f lbl_804CF460; /* returned when there's no active player */
extern const f32 lbl_80540008; /* 0.0f */

u8 fn_802413C8(UnkPlayer* player);
u8 fn_80250090(UnkPlayer* player);
u8 fn_80250D30(UnkPlayer* player);
u8 fn_802729F0(UnkPlayer* player, s32 arg1);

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

static inline u8 callPlayer_802729F0(s32 index, s32 arg1) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_802729F0(lbl_8053AC90->unk_0x4[index], arg1);
}

static inline u8 callPlayer_80250090(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80250090(lbl_8053AC90->unk_0x4[index]);
}

static inline u8 callPlayer_80250D30(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80250D30(lbl_8053AC90->unk_0x4[index]);
}

static inline u8 callPlayer_802413C8(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_802413C8(lbl_8053AC90->unk_0x4[index]);
}

static inline Vec3f* getPlayerPos(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return &lbl_804CF460;
    }
    if (!isPlayerActive(index)) {
        return &lbl_804CF460;
    }
    return &lbl_8053AC90->unk_0x4[index]->mPos;
}

s32 fn_80239108(s32 arg0) {
    s32 direction = -1;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && (callPlayer_802729F0(i, arg0) || callPlayer_80250090(i)) && callPlayer_80250D30(i) &&
            !callPlayer_802413C8(i) && !(getPlayerPos(i)->z > lbl_80540008)) {
            if (direction != -1 && direction != lbl_8053AC90->unk_0x4[i]->mDirection) {
                return 0;
            }
            count++;
            direction = lbl_8053AC90->unk_0x4[i]->mDirection;
        }
    }
    return count;
}
