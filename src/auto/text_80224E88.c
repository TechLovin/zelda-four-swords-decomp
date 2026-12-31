// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
} UnkVec2_80226AE0;

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} UnkRect_80226AE0;

typedef struct {
    u8 unk_0x0[0xCC];
    UnkRect_80226AE0 unk_0xCC;
    UnkRect_80226AE0 unk_0xDC;
} UnkStruct_802D6A9C;

typedef struct {
    u8 unk_0x00[0x20];
    void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const u16 lbl_8053FF4C[2];

UnkStruct_802D6A9C* fn_802D6A9C(void);
s32 fn_802F9908(void* arg0, s32 layer, s32 index);

static inline u8 isInRect(UnkRect_80226AE0* rect, UnkVec2_80226AE0* pos) {
    u8 result = FALSE;

    if (pos->x >= rect->left && pos->y >= rect->top && pos->x < rect->right && pos->y < rect->bottom) {
        result = TRUE;
    }
    return result;
}

static inline UnkRect_80226AE0* getLayerRect(UnkStruct_802D6A9C* self, s32 layer) {
    return layer < 8 ? &self->unk_0xCC : &self->unk_0xDC;
}

static inline s32 getTileIndex(UnkRect_80226AE0* rect, UnkVec2_80226AE0* pos) {
    s32 x = pos->x - rect->left;
    s32 y = pos->y - rect->top;

    if (x < 0) {
        x = 0;
    } else if (x >= 0x200) {
        x = 0x1FF;
    }
    if (y < 0) {
        y = 0;
    } else if (y >= 0x200) {
        y = 0x1FF;
    }
    return ((y & 0x100) << 1) | (x & 0x100) | (y & 0xF0) | ((x >> 4) & 0xF);
}

static inline u16 getTile(UnkVec2_80226AE0* pos, s32 layer) {
    UnkRect_80226AE0 rect = *getLayerRect(fn_802D6A9C(), layer);

    if (!isInRect(&rect, pos)) {
        return 0xF;
    }
    return fn_802F9908(lbl_8053AB10->unk_0x20, layer, getTileIndex(&rect, pos)) & 0x3FF;
}

static inline s32 isInTable(const u16* table, u16 tile) {
    s32 result = FALSE;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (tile == table[i]) {
            result = TRUE;
            break;
        }
    }
    return result;
}

s32 fn_80224E88(UnkVec2_80226AE0* pos, s32 layer) {
    u16 tile = getTile(pos, layer);
    s32 result = FALSE;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (tile == lbl_8053FF4C[i]) {
            result = TRUE;
            break;
        }
    }
    return result;
}
