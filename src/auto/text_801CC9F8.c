// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2;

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

extern const f32 lbl_8053EF9C; /* 7.0f */

UnkScene* fn_802D6A9C(void);
u16 fn_802265FC(const UnkVec2* pos, s32 layer);

BOOL fn_801CC9F8(const UnkVec2* pos, s32 layer) {
    UnkVec2 rightPos;
    UnkVec2 leftPos;
    UnkVec2 belowPos;
    UnkVec2 abovePos;
    BOOL result = FALSE;

    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0 && fn_802265FC(pos, layer) == 0) {
        UnkVec2_set(&rightPos, lbl_8053EF9C + pos->x, pos->y);
        if (fn_802265FC(&rightPos, layer) == 0) {
            UnkVec2_set(&leftPos, pos->x - lbl_8053EF9C, pos->y);
            if (fn_802265FC(&leftPos, layer) == 0) {
                UnkVec2_set(&belowPos, pos->x, lbl_8053EF9C + pos->y);
                if (fn_802265FC(&belowPos, layer) == 0) {
                    UnkVec2_set(&abovePos, pos->x, pos->y - lbl_8053EF9C);
                    if (fn_802265FC(&abovePos, layer) == 0) {
                        result = TRUE;
                    }
                }
            }
        }
    }
    return result;
}
