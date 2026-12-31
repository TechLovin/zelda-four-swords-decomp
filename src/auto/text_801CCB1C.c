// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2;

typedef struct UnkVec3 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void UnkVec2_set(UnkVec2* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

extern const f32 lbl_8053EFA0; /* 16.0f */

UnkScene* fn_802D6A9C(void);
u16 fn_802265FC(UnkVec2* pos, s32 layer);

BOOL fn_801CCB1C(const UnkVec3* pos, s32 layer) {
    f32 y = pos->y - pos->z;
    BOOL result = FALSE;
    UnkVec2 checkPos;
    UnkVec2 belowPos;

    checkPos.x = pos->x;
    checkPos.y = y;
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0 && fn_802265FC(&checkPos, layer) == 2) {
        belowPos.x = checkPos.x;
        belowPos.y = lbl_8053EFA0 + checkPos.y;
        if (fn_802265FC(&belowPos, layer) == 2) {
            result = TRUE;
        }
    }
    return result;
}
