// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

extern "C" s32 fn_8022F340(s32 index);
extern "C" void fn_803068D0(struct UnkPacket_802F53F4* packet);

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

static inline s32 getTile(UnkSprite* sprite) {
    return (sprite->mTileHigh << 8) | sprite->mTileLow;
}

static inline void setX(UnkSprite* sprite, s32 x) {
    sprite->mXHigh = x >> 8;
    sprite->mXLow = x;
}

void fn_803068D0(UnkPacket_802F53F4* packet) {
    s32 i;
    s32 sizeType;
    s32 buffer;
    UnkSprite* dst;
    const UnkSprite* src;
    UnkSprite* sprites;
    UnkSprite(*buffers)[SPRITE_COUNT];

    if (packet->mState != 0) {
        buffer = packet->mBuffer;
        buffers = lbl_80506F88[fn_8022F340(packet->mPlayer)];
        sprites = buffers[buffer];
        dst = sprites;
        src = packet->mSprites;
        sizeType = packet->mSizeType;

        for (i = 0; i < getPacketSize(sizeType) - 7; i++) {
            *dst++ = *src++;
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
