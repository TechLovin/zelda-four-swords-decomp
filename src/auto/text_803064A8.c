// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#define SPRITE_X_HIDDEN 0x180
#define SPRITE_Y_HIDDEN 0xE0

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

/* Same type as in text_803066F0.c */
typedef struct UnkEntry_80504A38 {
    /* 0x00 */ s32 mPriority;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 mLayer;
    /* 0x0C */ s32 mPlayer; /* -1: mPos is a world position, otherwise a position on this player's screen */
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

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern UnkEntry_80504A38 lbl_80505438[4][40];
extern UnkPacket_802F53F4 lbl_80506DE8[4];
extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_8022EA0C(s32 index);
u16 fn_8023D4F8(const Vec3f* pos, s32 index); /* y on the player's screen */
u16 fn_8023D9B0(const Vec3f* pos, s32 index); /* x on the player's screen */
s32 fn_8023DE58(s32 player);                  /* the player's layer */

void fn_803064A8(void* arg0, s32 index, s32 maxCount, s32 startCount) {
    s32 count = startCount;
    s32 player;
    s32 priority;
    s32 i;

    if (maxCount == 0) {
        return;
    }
    player = fn_8022EA0C(index);
    for (priority = 5; priority > 0; priority--) {
        for (i = 0; i < 40; i++) {
            UnkEntry_80504A38* entry = &lbl_80505438[index][i];

            if (!entry->mActive) {
                continue;
            }
            if ((entry->mLayer != fn_8023DE58(player) && entry->mPlayer != index) ||
                (lbl_8053AAF8->unk_0x4C == 0xB && !entry->unk_0x23)) {
                entry->mPriority = 0;
                entry->mDone = 1;
                continue;
            }
            if (entry->mPriority != priority && entry->mPlayer != index) {
                continue;
            }
            if (entry->mPlayer >= 0) {
                lbl_80506DE8[index].mSprites[count].mXHigh = (u32)(s32)entry->mPos.x >> 8;
                lbl_80506DE8[index].mSprites[count].mXLow = (s32)entry->mPos.x;
                lbl_80506DE8[index].mSprites[count].mY = (s32)entry->mPos.y;
            } else {
                u32 x = fn_8023D9B0(&entry->mPos, player) & 0x1FF;
                u8 y = fn_8023D4F8(&entry->mPos, player);

                if (x == SPRITE_X_HIDDEN || y == SPRITE_Y_HIDDEN) {
                    entry->mPriority = 0;
                    entry->mDone = 1;
                    continue;
                }
                lbl_80506DE8[index].mSprites[count].mXHigh = x >> 8;
                lbl_80506DE8[index].mSprites[count].mXLow = x;
                lbl_80506DE8[index].mSprites[count].mY = y;
            }
            if (entry->mTile > 0x3FF) {
                s32 tile = entry->mTile - 0x400;

                lbl_80506DE8[index].mSprites[count].mTileHigh = tile >> 8;
                lbl_80506DE8[index].mSprites[count].mTileLow = tile;
                lbl_80506DE8[index].mSprites[count].mKind = 2;
            } else {
                lbl_80506DE8[index].mSprites[count].mTileHigh = entry->mTile >> 8;
                lbl_80506DE8[index].mSprites[count].mTileLow = entry->mTile;
                lbl_80506DE8[index].mSprites[count].mKind = entry->mKind;
            }
            lbl_80506DE8[index].mSprites[count].unk_0x3_4 = entry->unk_0x21;
            lbl_80506DE8[index].mSprites[count].unk_0x3_3 = entry->unk_0x22;
            entry->mDone = 1;
            count++;
            if (count >= maxCount) {
                return;
            }
        }
    }
}
