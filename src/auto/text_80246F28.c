// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkPlayer {
    u8 unk_0x0[0x4];
    s32 unk_0x4; /* player index */
    u8 unk_0x8[0xC80 - 0x8];
    u8 unk_0xC80;
    u8 unk_0xC81[0xCA0 - 0xC81];
    u8 unk_0xCA0;
    u8 unk_0xCA1[0xCE9 - 0xCA1];
    u8 unk_0xCE9;
    u8 unk_0xCEA[0xCEE - 0xCEA];
    u8 unk_0xCEE;
    u8 unk_0xCEF[0xD60 - 0xCEF];
    s32 unk_0xD60; /* index of the player this one follows, or negative */
    u8 unk_0xD64[0x120C - 0xD64 - 0x22];
    u8 unk_0x11EA;
    u8 unk_0x11EB;
    s32 unk_0x11EC; /* controller index */
    u8 unk_0x11F0[0x120C - 0x11F0];
    s32 unk_0x120C;
    u8 unk_0x1210[0x1215 - 0x1210];
    u8 unk_0x1215;
    u8 unk_0x1216[0x1224 - 0x1216];
    s32 unk_0x1224;
} UnkPlayer;

extern void* lbl_8053AD30; /* global instance */

s32 fn_8022CAF8(s32 index);
s32 fn_8022F3DC(s32 index);
u8 fn_8022F514(s32 index);
s32 fn_80234004(s32 index);
f32 fn_80309D90(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);

static inline u8 isPlayerReady(UnkPlayer* player) {
    if (!player->unk_0xC80) {
        return 0;
    }
    if (player->unk_0xCEE) {
        return 0;
    }
    if (player->unk_0x1215) {
        return 0;
    }
    if (!player->unk_0xCA0) {
        return 0;
    }
    if (!player->unk_0xCE9) {
        return 0;
    }
    return 1;
}

static inline BOOL isFollowing(s32 index, s32 leader) {
    return leader == fn_8022F3DC(index);
}

static inline s32 getLeader(UnkPlayer* player) {
    return player->unk_0xD60;
}

static inline BOOL hasLeader(UnkPlayer* player) {
    return getLeader(player) >= 0;
}

static inline BOOL hasSameLeader(UnkPlayer* player, s32 index) {
    return isFollowing(index, getLeader(player));
}

static inline s32 getGroupSize(UnkPlayer* player) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == player->unk_0x4) {
            count++;
        } else if (fn_8022F514(i)) {
            if (hasLeader(player)) {
                if (hasSameLeader(player, i)) {
                    count++;
                }
            } else if (isFollowing(i, player->unk_0x4)) {
                count++;
            }
        } else if (i == player->unk_0xD60) {
            count++;
        }
    }
    return count;
}

static inline s32 getFormation(UnkPlayer* player) {
    if (getGroupSize(player) <= 1) {
        return 5;
    }
    if (player->unk_0xD60 >= 0) {
        return fn_8022CAF8(player->unk_0xD60);
    }
    return player->unk_0x120C;
}

static inline s32 getActiveOrder(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return fn_80234004(player->unk_0xD60);
    }
    return player->unk_0x1224;
}

static inline s32 getGroupOrder(UnkPlayer* player) {
    s32 count;
    s32 i;

    if (player->unk_0xD60 < 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < player->unk_0x4; i++) {
        if (hasSameLeader(player, i)) {
            count++;
        }
    }
    return count + 1;
}

static inline u8 isPlayerControllable(UnkPlayer* player) {
    if (!isPlayerReady(player)) {
        return 0;
    }
    if ((getFormation(player) == 4 && getActiveOrder(player) != getGroupOrder(player)) || !player->unk_0x11EA) {
        return 0;
    }
    return 1;
}

extern const f32 lbl_80540034; /* 0.0f */
f32 fn_80246F28(UnkPlayer* player) {
    return !isPlayerControllable(player) ? lbl_80540034 : fn_80309D90(lbl_8053AD30, fn_8030AAF4(player->unk_0x11EC));
}
