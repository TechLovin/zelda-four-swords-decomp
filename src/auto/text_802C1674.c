// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct UnkStruct_802C1674 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 pad_0x14[0xC4 - 0x14];
    /* 0x0C4 */ u8 unk_0xC4;
    /* 0x0C5 */ u8 pad_0xC5[0x230 - 0xC5];
    /* 0x230 */ f32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ u32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 pad_0x244[0x280 - 0x244];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 pad_0x284[0x2A8 - 0x284];
    /* 0x2A8 */ u16 unk_0x2A8;
    /* 0x2AA */ u8 pad_0x2AA[0x2AF - 0x2AA];
    /* 0x2AF */ u8 unk_0x2AF;
    /* 0x2B0 */ u8 pad_0x2B0[0x2B5 - 0x2B0];
    /* 0x2B5 */ u8 unk_0x2B5;
} UnkStruct_802C1674;

void* fn_802D6A9C(void);
u8 fn_802D6D70(void* scene, const Vec2f* pos, const Vec2f* key, u32 params, u32 id);

#pragma exceptions on

static inline u32 makeParams(s32 arg0, u8 arg1, s32 arg2, u16 arg3, u8 layer) {
    return (arg0 << 30) | (arg1 << 29) | ((arg2 & 0x1F) << 24) | (arg3 << 8) | layer;
}

static inline u32 packParams(s32 arg0, u8 arg1, s32 arg2, u16 arg3, u8 layer) {
    u32 params = arg0 << 30;
    return params | (arg1 << 29) | ((arg2 & 0x1F) << 24) | (arg3 << 8) | layer;
}

static inline u32 getParams(const UnkStruct_802C1674* self) {
    u32 params = self->unk_0x23C << 30;
    params |= self->unk_0x2B5 << 29;
    return params | ((self->unk_0x280 & 0x1F) << 24) | (self->unk_0x2A8 << 8) | (self->mLayer & 0xFF);
}

static inline u32 getPlayerParam(s32 player) {
    return player << 30;
}

static inline u32 joinParams(u32 player, u8 arg1, s32 arg2, u16 arg3, u8 layer) {
    return player | (arg1 << 29) | ((arg2 & 0x1F) << 24) | (arg3 << 8) | layer;
}

static inline void addEntryCopy(const Vec2f* pos, const Vec2f* key, u32 params, u32 id) {
    Vec2f entryPos;
    Vec2f entryKey;

    entryKey = *key;
    entryPos = *pos;
    fn_802D6D70(fn_802D6A9C(), &entryPos, &entryKey, params, id);
}

static inline void addEntryXY(f32 x, f32 y, f32 keyX, f32 keyY, u32 params, u32 id) {
    Vec2f pos;
    Vec2f key;

    key.x = keyX;
    key.y = keyY;
    pos.x = x;
    pos.y = y;
    addEntryCopy(&pos, &key, params, id);
}

static inline BOOL canAddEntry(const UnkStruct_802C1674* self) {
    if (self->unk_0x240 == 4 && self->unk_0xC4 == 0) {
        if (self->unk_0x2AF == 0) {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

static inline void addEntryKey(Vec2f key, Vec2f pos, u32 params, u32 id) {
    fn_802D6D70(fn_802D6A9C(), &pos, &key, params, id);
}

static inline void addEntry(Vec2f pos, Vec2f key, u32 params, u32 id) {
    fn_802D6D70(fn_802D6A9C(), &pos, &key, params, id);
}

static inline BOOL isUnk2AF(const UnkStruct_802C1674* self) {
    return self->unk_0x2AF != 0;
}

void fn_802C1674(UnkStruct_802C1674* self) {
    if (self->unk_0x240 != 4 || self->unk_0xC4 != 0) {
        return;
    } else if (self->unk_0x2AF == 0) {
        return;
    }

    if (self->unk_0x2A8 != 0xFFFF) {
        Vec2f pos;
        Vec2f key;
        u32 params = joinParams(getPlayerParam(self->unk_0x23C), self->unk_0x2B5, self->unk_0x280, self->unk_0x2A8,
                                self->mLayer);
        u32 id = self->unk_0x238;

        key.x = self->unk_0x230;
        key.y = self->unk_0x234;
        pos.x = self->mPosX;
        pos.y = self->mPosY;
        addEntryCopy(&pos, &key, params, id);
        self->unk_0x2A8 = 0xFFFF;
        self->unk_0x2AF = 0;
    }
}
