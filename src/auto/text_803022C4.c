// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#define PLAYER_COUNT 4
#define SPRITE_COUNT 19

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

/* A file to send to a player's GBA, same type as in text_803049F0.c */
typedef struct UnkTransfer {
    /* 0x000 */ char mFileName[0x100];
    /* 0x100 */ s32 mWordCount;
    /* 0x104 */ s32 unk_0x104;
    /* 0x108 */ u8 unk_0x108[0x4];
    /* 0x10C */ s32 unk_0x10C;
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ u32 mGbaAddress;
    /* 0x118 */ u8 unk_0x118;
    /* 0x119 */ u8 unk_0x119;
    /* 0x11A */ u8 unk_0x11A;
} UnkTransfer; /* size 0x11C */

/* Same type as in text_803064A8.c */
typedef struct UnkEntry_80504A38 {
    /* 0x00 */ s32 mPriority;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 mLayer;
    /* 0x0C */ s32 mPlayer;
    /* 0x10 */ Vec3f mPos;
    /* 0x1C */ s32 mTile;
    /* 0x20 */ u8 mKind;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 mActive;
    /* 0x25 */ u8 mDone;
} UnkEntry_80504A38; /* size 0x28 */

/* a GBA sprite: tile and x position are split over two bytes */
typedef struct UnkSprite {
    /* 0x0 */ u8 mTileLow;
    /* 0x1 */ u8 mY;
    /* 0x2 */ u8 mXLow;
    /* 0x3 */ u8 mKind : 3;
    u8 unk_0x3_4 : 1;
    u8 unk_0x3_3 : 1;
    u8 mTileHigh : 2;
    u8 mXHigh : 1;
} UnkSprite; /* size = 0x4 */

typedef struct UnkPacket_802F53F4 {
    /* 0x00 */ u8 unk_0x0[0x18];
    /* 0x18 */ UnkSprite mSprites[20];
} UnkPacket_802F53F4; /* size = 0x68 */

/* what a screen shows of the players */
typedef struct UnkPacket_803022C4 {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ union {
        u8 mFlags;
        struct {
            u8 mPlayerMask : 4;
            u8 : 4;
        };
    };
    /* 0x02 */ u8 : 3;
    u8 mState : 3;
    u8 : 2;
    /* 0x03 */ u8 unk_0x3[0x8 - 0x3];
    /* 0x08 */ UnkSprite mSprites[PLAYER_COUNT];
} UnkPacket_803022C4;

// Same objects as in text_8030979C.c; C++ keeps them in this order.
#pragma cplusplus on
u8 lbl_804DBC18[4][0x8000];
UnkTransfer lbl_804FBC18[4][32]; /* transfer queue of each player */
s32 lbl_80504A18[4];
s32 lbl_80504A28[4]; /* next free entry of each queue */
UnkEntry_80504A38 lbl_80504A38[4][16];
UnkEntry_80504A38 lbl_80505438[4][40];
u32 lbl_80506D38[4];
u8 lbl_80506D48[0x30];
f32 lbl_80506D78[4]; /* sprite angle of each screen */
s32 lbl_80506D88[4];
s32 lbl_80506D98[4];
u8 lbl_80506DA8[4][4]; /* priority of each player on each screen */
u8 lbl_80506DB8[4][4];
u8 lbl_80506DC8[4][4];
s32 lbl_80506DD8[4]; /* player of each screen */
UnkPacket_802F53F4 lbl_80506DE8[4];
UnkSprite lbl_80506F88[4][2][SPRITE_COUNT];
#pragma cplusplus reset

s32 fn_803074A4(s32 kind, s32 tile); /* priority of a sprite */
void fn_80302C34(const UnkSprite* sprite, s32 screen, s32 player, u8 playerMask, u8 arg4);
void fn_80302F9C(const UnkSprite* sprite, u8 arg1, u8 arg2, f32 angle);

static inline s32 getPlayerPriority(u8 playerMask, s32 screen, s32 player) {
    s32 mask = playerMask;

    if (((mask >> player) & 1) != ((mask >> lbl_80506DD8[screen]) & 1)) {
        return -1;
    }
    return lbl_80506DA8[screen][player];
}

/* flags: the players' mask is in the upper 4 bits */
static inline s32 getPriorityByFlags(u8 flags, s32 screen, s32 player) {
    s32 mask = flags >> 4;

    if (((mask >> player) & 1) != ((mask >> lbl_80506DD8[screen]) & 1)) {
        return -1;
    }
    return lbl_80506DA8[screen][player];
}

static inline s32 getPriority(s32 mask, s32 screen, s32 player) {
    if (((mask >> player) & 1) != ((mask >> lbl_80506DD8[screen]) & 1)) {
        return -1;
    }
    return lbl_80506DA8[screen][player];
}

/* sorts the players from front to back */
static inline void sortPlayers(const UnkPacket_803022C4* packet, s32 screen, s32* order) {
    s32 mask = packet->mPlayerMask;
    s32 n;
    s32 i;

    for (n = PLAYER_COUNT - 1; n > 0; n--) {
        for (i = 0; i < n; i++) {
            if (getPriority(mask, screen, order[i]) < getPriority(mask, screen, order[i + 1]) ||
                (getPriority(mask, screen, order[i]) == getPriority(mask, screen, order[i + 1]) &&
                 packet->mSprites[order[i]].mY < packet->mSprites[order[i + 1]].mY)) {
                s32 player = order[i];
                order[i] = order[i + 1];
                order[i + 1] = player;
            }
        }
    }
}

static inline BOOL isHidden(const UnkSprite* sprite) {
    return sprite->mXHigh == 1 && sprite->mXLow == 0x80;
}

static inline s32 getTile(const UnkSprite* sprite) {
    return (sprite->mTileHigh << 8) | sprite->mTileLow;
}

static inline s32 getSpritePriority(const UnkSprite* sprite) {
    return fn_803074A4(sprite->mKind, getTile(sprite));
}

#pragma cplusplus on
extern "C" void fn_803022C4(const UnkPacket_803022C4* packet, s32 screen, u8 arg2, u8 arg3) {
    s32 order[PLAYER_COUNT];

    for (int n = 0; n < PLAYER_COUNT; n++) {
        order[n] = n;
    }
    u8 mask = packet->mPlayerMask;
    for (int n = PLAYER_COUNT - 1; n > 0; n--) {
        for (int m = 0; m < n; m++) {
            if (getPlayerPriority(mask, screen, order[m]) < getPlayerPriority(mask, screen, order[m + 1]) ||
                (getPlayerPriority(mask, screen, order[m]) == getPlayerPriority(mask, screen, order[m + 1]) &&
                 packet->mSprites[order[m]].mY < packet->mSprites[order[m + 1]].mY)) {
                s32 player = order[m];
                order[m] = order[m + 1];
                order[m + 1] = player;
            }
        }
    }

    UnkSprite(*sprites)[SPRITE_COUNT] = lbl_80506F88[screen];
    s32 i = SPRITE_COUNT - 1;
    s32 j = SPRITE_COUNT - 1;
    s32 k = PLAYER_COUNT - 1;
    while (i >= 0 && sprites[0][i].mXHigh == 1 && sprites[0][i].mXLow == 0x80) {
        i--;
    }
    while (j >= 0 && sprites[1][j].mXHigh == 1 && sprites[1][j].mXLow == 0x80) {
        j--;
    }
    if (packet->mState <= 1) {
        arg3 = 1;
    }

    while (i >= 0 || j >= 0 || k >= 0) {
        s32 playerPriority = k >= 0 ? getPlayerPriority(packet->mPlayerMask, screen, order[k]) : 0xFF;
        s32 priority0 = i >= 0 ? getSpritePriority(&sprites[0][i]) : 0xFF;
        s32 priority1 = j >= 0 ? getSpritePriority(&sprites[1][j]) : 0xFF;

        if (j >= 0 &&
            (k < 0 || priority1 < playerPriority ||
             (priority1 == playerPriority && packet->mSprites[order[k]].mY >= sprites[1][j].mY)) &&
            (i < 0 || priority0 > priority1 ||
             (priority0 == priority1 && sprites[0][i].mY >= sprites[1][j].mY))) {
            if (priority1 >= 2) {
                fn_80302F9C(&sprites[1][j], arg2, arg3, lbl_80506D78[screen]);
            }
            j--;
            while (j >= 0 && sprites[1][j].mXHigh == 1 && sprites[1][j].mXLow == 0x80) {
                j--;
            }
        } else if (i >= 0 && (k < 0 || priority0 < playerPriority ||
                              (priority0 == playerPriority && packet->mSprites[order[k]].mY >= sprites[0][i].mY))) {
            if (priority0 >= 2) {
                fn_80302F9C(&sprites[0][i], arg2, arg3, lbl_80506D78[screen]);
            }
            i--;
            while (i >= 0 && sprites[0][i].mXHigh == 1 && sprites[0][i].mXLow == 0x80) {
                i--;
            }
        } else {
            if (getPlayerPriority(packet->mPlayerMask, screen, order[k]) >= 2) {
                fn_80302C34(&packet->mSprites[order[k]], screen, order[k], packet->mPlayerMask, arg2);
            }
            k--;
        }
    }
}
#pragma cplusplus reset
