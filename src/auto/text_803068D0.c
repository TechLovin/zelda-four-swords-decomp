// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define SPRITE_COUNT 19
#define SPRITE_X_HIDDEN 0x180

/* a GBA sprite: tile and x position are split over two bytes */
typedef struct UnkSprite {
    /* 0x0 */ u8 mTileLow;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 mXLow;
    /* 0x3 */ u8 mKind : 3;
    u8 : 2;
    u8 mTileHigh : 2;
    u8 mXHigh : 1;
} UnkSprite; /* size = 0x4 */

typedef struct UnkPacket_802F53F4 {
    /* 0x00 */ u8 unk_0x0[2];
    /* 0x02 */ u8 : 1;
    u8 mBuffer : 1;
    u8 : 1;
    u8 mState : 3;
    u8 mPlayer : 2;
    /* 0x03 */ u8 mType : 4;
    u8 : 2;
    u8 mSizeType : 2;
    /* 0x04 */ u8 unk_0x4[0x18 - 0x4];
    /* 0x18 */ UnkSprite mSprites[20];
} UnkPacket_802F53F4; /* size = 0x68 */

extern UnkSprite lbl_80506F88[4][2][SPRITE_COUNT];
extern const u8 lbl_80541618[4]; /* packet size in words */

s32 fn_8022F340(s32 index);

static inline s32 getPacketSize(s32 sizeType) {
    return lbl_80541618[sizeType];
}

/* returns the number of sprites in the packet */
static inline s32 copySprites(UnkSprite* dst, const UnkSprite* src, s32 sizeType) {
    s32 i;

    for (i = 0; i < getPacketSize(sizeType) - 7; i++) {
        *dst++ = *src++;
    }
    return i;
}

static inline s32 getTile(UnkSprite* sprite) {
    return (sprite->mTileHigh << 8) | sprite->mTileLow;
}

static inline void setX(UnkSprite* sprite, s32 x) {
    sprite->mXHigh = x >> 8;
    sprite->mXLow = x;
}

void fn_803068D0(UnkPacket_802F53F4* packet) {
    if (packet->mState != 0) {
        s32 buffer = packet->mBuffer;
        UnkSprite(*buffers)[SPRITE_COUNT] = lbl_80506F88[fn_8022F340(packet->mPlayer)];
        UnkSprite* sprites = buffers[buffer];
        const UnkSprite* src = packet->mSprites;
        u8 type = packet->mType;
        UnkSprite* dst;
        s32 i;

        for (i = 0, dst = sprites; i < getPacketSize(type) - 7; i++, src++, dst++) {
            *dst = *src;
        }
        for (; i < SPRITE_COUNT; i++) {
            setX(&sprites[i], SPRITE_X_HIDDEN);
        }

        sprites = buffers[buffer ^ 1];
        for (i = 0; i < SPRITE_COUNT; i++) {
            UnkSprite* sprite = &sprites[i];

            if (sprite->mKind == 2 && getTile(sprite) < 0x45) {
                setX(sprite, SPRITE_X_HIDDEN);
            }
        }
    }
}
