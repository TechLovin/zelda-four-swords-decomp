// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4; /* player index */
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x464 - 0x3B8];
    /* 0x0464 */ s32 unk_0x464; /* countdown timer */
    /* 0x0468 */ u8 unk_0x468[0xC10 - 0x468];
    /* 0x0C10 */ s32 unk_0xC10;
    /* 0x0C14 */ s32 unk_0xC14;
    /* 0x0C18 */ u8 unk_0xC18[0xD60 - 0xC18];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x82 - 0x80];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

typedef struct UnkClass_8053AED0 {
    /* 0x000 */ u8 unk_0x0[0x255];
    /* 0x255 */ u8 unk_0x255; /* one bit per player */
} UnkClass_8053AED0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkClass_8053AED0* lbl_8053AED0;

s32 fn_8023725C(s32 index);
s32 fn_802373EC(s32 index);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline s32 getPlayerIndex(UnkPlayer* player) {
    return player->unk_0x4;
}

/* Same code as fn_802416C4, inlined here. */
static inline s32 getUnkC10(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return fn_802373EC(player->unk_0xD60);
    }
    return player->unk_0xC10;
}

/* Same code as fn_802415CC, inlined here. */
static inline s32 getUnkC14(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return fn_8023725C(player->unk_0xD60);
    }
    if (player->unk_0xC10 == 0) {
        return 0;
    }
    return player->unk_0xC14;
}

/* Parameters of the 'LSTI' actor. */
static inline s32 makeLstiParams(s32 index, s32 arg1, s32 arg2) {
    return arg1 | ((arg2 << 22) | (index << 17));
}

static inline void spawnLsti(UnkPlayer* player, s32 index, s32 arg2, s32 arg3) {
    fn_801F9484(fn_801F856C(), 'LSTI', player->mLayer, &player->mPos, makeLstiParams(index, arg2, arg3), -1, -1);
}

static inline void dropLsti(UnkPlayer* player) {
    s32 index = player->unk_0x4;
    s32 type = getUnkC10(player);
    s32 level = getUnkC14(player);

    spawnLsti(player, index, type, level);
}

/* Same code as fn_8024157C, inlined here. */
static inline BOOL setUnkC14(UnkPlayer* player, s32 arg1) {
    if (player->unk_0xC10 == 0 || (arg1 >= 2 && player->unk_0xC10 == 2)) {
        return FALSE;
    }
    player->unk_0xC14 = arg1;
    lbl_8053AED0->unk_0x255 |= (u8)(1 << player->unk_0x4);
    return TRUE;
}

/* Same code as fn_80241618, inlined here. */
static inline BOOL setUnkC10(UnkPlayer* player, s32 arg1, s32 arg2) {
    player->unk_0xC10 = arg1;
    if (player->unk_0xC10 == 0) {
        player->unk_0xC14 = 0;
    } else {
        setUnkC14(player, arg2);
    }
    if (player->unk_0xC10 != 0) {
        lbl_8053AED0->unk_0x255 |= (u8)(1 << player->unk_0x4);
        if (lbl_8053AAF8->unk_0x7F == 0 && player->unk_0x464 < 60) {
            player->unk_0x464 = 60;
        }
    }
    return TRUE;
}

void fn_8024E500(UnkPlayer* player) {
    if ((lbl_8053AAF8->unk_0x82 & (u8)(1 << player->unk_0x4)) && getUnkC10(player) != 0) {
        s32 index = getPlayerIndex(player);
        s32 type = getUnkC10(player);
        s32 level = getUnkC14(player);

        fn_801F9484(fn_801F856C(), 'LSTI', player->mLayer, &player->mPos, makeLstiParams(index, type, level), -1, -1);
        setUnkC10(player, 0, 1);
    }
}
