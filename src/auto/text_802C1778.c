// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct UnkStruct_802C1778 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 pad_0x14[0xCC - 0x14];
    /* 0x0CC */ u8 unk_0xCC;
    /* 0x0CD */ u8 pad_0xCD[0xD0 - 0xCD];
    /* 0x0D0 */ s32 unk_0xD0;
    /* 0x0D4 */ u8 pad_0xD4[0x198 - 0xD4];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0x230 - 0x19C];
    /* 0x230 */ f32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ u32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 pad_0x244[0x280 - 0x244];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 pad_0x284[0x2A8 - 0x284];
    /* 0x2A8 */ u16 unk_0x2A8;
    /* 0x2AA */ u8 pad_0x2AA[0x2B5 - 0x2AA];
    /* 0x2B5 */ u8 unk_0x2B5;
} UnkStruct_802C1778;

u8 fn_8022F478(s32 index);
s32 fn_8023EF50(s32 index);
void* fn_802D6A9C(void);
u8 fn_802D6D70(void* scene, const Vec2f* pos, const Vec2f* key, u32 params, u32 id);

#pragma exceptions on

static inline s32 getState(const UnkStruct_802C1778* self) {
    return self->unk_0x198;
}

static inline u16 getEntryId(const UnkStruct_802C1778* self) {
    return self->unk_0x2A8;
}

static inline u32 makeParams(s32 arg0, u8 arg1, s32 arg2, u16 arg3, u8 layer) {
    return (arg0 << 30) | (arg1 << 29) | ((arg2 & 0x1F) << 24) | (arg3 << 8) | layer;
}

static inline void addEntryCopy(const Vec2f* pos, const Vec2f* key, u32 params, u32 id) {
    Vec2f entryPos;
    Vec2f entryKey;

    entryKey = *key;
    entryPos = *pos;
    fn_802D6D70(fn_802D6A9C(), &entryPos, &entryKey, params, id);
}

static inline void addEntry(UnkStruct_802C1778* self) {
    Vec2f pos;
    Vec2f key;
    u32 params = makeParams(self->unk_0x23C, self->unk_0x2B5, self->unk_0x280, getEntryId(self), self->mLayer);
    u32 id = self->unk_0x238;

    key.x = self->unk_0x230;
    key.y = self->unk_0x234;
    pos.x = self->mPosX;
    pos.y = self->mPosY;
    addEntryCopy(&pos, &key, params, id);
    self->unk_0x2A8 = 0xFFFF;
}

void fn_802C1778(UnkStruct_802C1778* self) {
    if (self->mLayer >= 8 && self->unk_0x2A8 != 0xFFFF) {
        if (fn_8022F478(self->unk_0x23C) == TRUE) {
            if (fn_8023EF50(self->unk_0x23C) != getState(self)) {
                return;
            }
        } else if (fn_8022F478(self->unk_0xD0) == TRUE && self->unk_0x240 == 10) {
            if (!self->unk_0xCC) {
                return;
            }
        } else {
            return;
        }

        {
            Vec2f pos;
            Vec2f key;
            u32 params = makeParams(self->unk_0x23C & 3, self->unk_0x2B5, self->unk_0x280, getEntryId(self), self->mLayer);
            u32 id = self->unk_0x238;

            key.x = self->unk_0x230;
            key.y = self->unk_0x234;
            pos.x = self->mPosX;
            pos.y = self->mPosY;
            addEntryCopy(&pos, &key, params, id);
            self->unk_0x2A8 = 0xFFFF;
        }
    }
}
