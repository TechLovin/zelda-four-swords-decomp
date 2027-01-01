// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; /* size = 0x8 */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_0xBF0 {
    /* 0x00 */ u8 pad_0x0[0xB4];
    /* 0xB4 */ u8 unk_0xB4;
} UnkStruct_0xBF0;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0[0x344];
    /* 0x0344 */ Vec3f mVelocity;
    /* 0x0350 */ u8 pad_0x350[0x3DC - 0x350];
    /* 0x03DC */ s32 unk_0x3DC; /* direction */
    /* 0x03E0 */ u8 pad_0x3E0[0xBF0 - 0x3E0];
    /* 0x0BF0 */ UnkStruct_0xBF0* unk_0xBF0;
    /* 0x0BF4 */ u8 pad_0xBF4[0xC9C - 0xBF4];
    /* 0x0C9C */ s32 unk_0xC9C; /* countdown */
    /* 0x0CA0 */ u8 pad_0xCA0[0x117C - 0xCA0];
    /* 0x117C */ s32 unk_0x117C[4];
    /* 0x118C */ s32 unk_0x118C[4];   /* input timers, newest first */
    /* 0x119C */ u8 unk_0x119C[4][4]; /* stick direction history, newest first */
    /* 0x11AC */ s32 unk_0x11AC;
    /* 0x11B0 */ u8 pad_0x11B0[0x11D4 - 0x11B0];
    /* 0x11D4 */ s32 unk_0x11D4;
} UnkPlayer;

extern const Vec2f lbl_8046BCA8[4]; /* velocity per direction */
extern const f32 lbl_805402DC;      /* -4.0f */

u8 fn_8023EA28(s32 index);
s32 fn_80240644(UnkPlayer* player); /* leader of a player */
u8 fn_80240808(UnkPlayer* player);  /* has a leader */
s32 fn_80241544(UnkPlayer* player);
u8 fn_80243234(UnkPlayer* player);
u8 fn_802466B4(UnkPlayer* player);
s32 fn_802486A0(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_802DEBF8(void);

static inline u8 areTimersRunning(UnkPlayer* player) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (player->unk_0x117C[i] <= 0) {
            return FALSE;
        }
    }
    return TRUE;
}

static inline s32 countStickInputs(UnkPlayer* player) {
    s32 i;
    s32 j;
    u8 pressed;

    for (i = 0; i < 4; i++) {
        if (player->unk_0x118C[i] <= 0) {
            return i;
        }
        pressed = FALSE;
        for (j = 0; j < 4; j++) {
            if (player->unk_0x119C[i][j] == 1) {
                pressed = TRUE;
            }
        }
        if (!pressed) {
            return i;
        }
    }
    return 4;
}

s32 fn_80275D9C(UnkPlayer* player) {
    if (player->unk_0xC9C > 0) {
        return FALSE;
    }
    if (fn_80240808(player) && fn_802486A0(player) == 5) {
        return FALSE;
    }
    if (fn_80240808(player) && fn_8023EA28(fn_80240644(player)) && fn_802486A0(player) != 4) {
        return FALSE;
    }
    if (fn_802DEBF8()) {
        return FALSE;
    }
    if (fn_80241544(player) <= 0) {
        return FALSE;
    }

    if (fn_802466B4(player)) {
        if (areTimersRunning(player)) {
            if (fn_80251AEC(player, 9)) {
                player->unk_0x11AC = 2;
                return TRUE;
            }
        } else if (countStickInputs(player) >= 3) {
            if (fn_80251AEC(player, 9)) {
                player->unk_0x11AC = 3;
                return TRUE;
            }
        } else if (player->unk_0x11D4 > 0) {
            if (fn_80251AEC(player, 9)) {
                player->unk_0x11AC = 4;
                return TRUE;
            }
        } else if (player->unk_0xBF0->unk_0xB4) {
            if (fn_80243234(player)) {
                if (fn_80251AEC(player, 7)) {
                    player->mVelocity.x = lbl_8046BCA8[player->unk_0x3DC].x;
                    player->mVelocity.y = lbl_8046BCA8[player->unk_0x3DC].y;
                    player->mVelocity.z = lbl_805402DC;
                    return TRUE;
                }
            } else if (fn_80251AEC(player, 5)) {
                return TRUE;
            }
        } else if (fn_80251AEC(player, 4)) {
            return TRUE;
        }
    }
    return FALSE;
}
