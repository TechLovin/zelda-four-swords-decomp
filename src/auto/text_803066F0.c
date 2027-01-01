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

typedef struct UnkEntry_80504A38 {
    /* 0x00 */ s32 mPriority;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 mLayer;
    /* 0x0C */ s32 unk_0x0C;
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
    /* 0x50 */ u8 unk_0x50[0x88 - 0x50];
    /* 0x88 */ u8 unk_0x88;
} UnkStruct_8053AAF8;

extern UnkEntry_80504A38 lbl_80504A38[4][16];
extern UnkPacket_802F53F4 lbl_80506DE8[4];
extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_8022EA0C(s32 index);
u16 fn_8023D4F8(const Vec3f* pos, s32 index); /* y on the player's screen */
u16 fn_8023D9B0(const Vec3f* pos, s32 index); /* x on the player's screen */
s32 fn_8023DE58(s32 player);                  /* the player's layer */

static inline u8 isMode0B(UnkStruct_8053AAF8* self) {
    return self->unk_0x4C == 0xB;
}

static inline u8 isLayerCheckMode(UnkStruct_8053AAF8* self) {
    u8 mode0B = isMode0B(self);

    return mode0B || self->unk_0x88;
}

static inline void setX(UnkSprite* sprite, s32 x) {
    sprite->mXHigh = x >> 8;
    sprite->mXLow = x;
}

static inline void setTile(UnkSprite* sprite, s32 tile) {
    sprite->mTileHigh = tile >> 8;
    sprite->mTileLow = tile;
}

s32 fn_803066F0(void* arg0, s32 index, s32 maxCount) {
    s32 count = 0;
    s32 largeCount = 0;
    UnkSprite* sprite = lbl_80506DE8[index].mSprites;
    s32 player = fn_8022EA0C(index);
    s32 priority;
    s32 i;

    for (priority = 5; priority >= 0; priority--) {
        UnkEntry_80504A38* entry = lbl_80504A38[index];

        for (i = 0; i < 16; i++) {
            if (entry->mActive == 1 && entry->mPriority == priority) {
                u16 x;
                u8 y;

                if (entry->mLayer != fn_8023DE58(player) ||
                    ((isMode0B(lbl_8053AAF8) || lbl_8053AAF8->unk_0x88) && !entry->unk_0x23)) {
                    entry->mDone = 1;
                    entry++;
                    continue;
                }
                x = fn_8023D9B0(&entry->mPos, player) & 0x1FF;
                y = fn_8023D4F8(&entry->mPos, player);
                if (x == SPRITE_X_HIDDEN || y == SPRITE_Y_HIDDEN) {
                    entry->mDone = 1;
                    entry++;
                    continue;
                }
                if (entry->mKind >= 4) {
                    if (largeCount >= 4) {
                        entry->mDone = 1;
                        entry++;
                        continue;
                    }
                    largeCount++;
                }
                setX(sprite, x);
                sprite->mY = y;
                setTile(sprite, entry->mTile);
                sprite->mKind = entry->mKind;
                sprite->unk_0x3_4 = entry->unk_0x21;
                sprite->unk_0x3_3 = entry->unk_0x22;
                entry->mDone = 1;
                count++;
                if (count >= maxCount) {
                    return count;
                }
                sprite++;
            }
            entry++;
        }
    }
    return count;
}
