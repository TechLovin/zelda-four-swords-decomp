// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x00C - 0x008];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x098 - 0x018];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x248 - 0x09C];
    /* 0x248 */ s32 mState;
} UnkActor;

extern void* lbl_8053AC98;

extern const f32 lbl_8053FF08; /* 1.0f */
extern const f32 lbl_8053FF0C; /* -1.0f */
extern const f32 lbl_8053FF10; /* -8.0f */
extern const f32 lbl_8053FF14; /* 8.0f */
extern const f32 lbl_8053FF18; /* 16.0f */
extern const f32 lbl_8053FF1C; /* 0.0f */
extern const f32 lbl_8053FF20; /* -16.0f */

void fn_802A20F0(void* self, Vec3f* pos, s32 arg2, s32 layer, s32 arg4, s32 arg5);

static inline void hitTileAt(UnkActor* self, f32 x, f32 y) {
    Vec3f pos;
    f32 z = lbl_8053FF1C;
    s32 layer = self->mLayer;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    fn_802A20F0(lbl_8053AC98, &pos, -1, layer, 0, 0);
}

static inline void Vec3f_set(Vec3f* __restrict v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void hitTile(UnkActor* self, f32 x, f32 y) {
    Vec3f pos;

    Vec3f_set(&pos, x, y, lbl_8053FF1C);
    fn_802A20F0(lbl_8053AC98, &pos, -1, self->mLayer, 0, 0);
}

void fn_802238CC(UnkActor* self) {
    f32 x0 = lbl_8053FF08;
    f32 y0 = x0;
    f32 x1 = lbl_8053FF0C;
    f32 y1 = x1;

    if (self->mState == 5) {
        x0 = lbl_8053FF10;
        y0 = x0;
        x1 = lbl_8053FF14;
        y1 = x1;
        switch (self->mDirection) {
            case 0: {
                f32 y, x;
                x = lbl_8053FF18;
                y = lbl_8053FF1C;
                x0 += x;
                y0 += y;
                x1 += x;
                y1 += y;
                break;
            }
            case 1: {
                f32 y, x;
                x = lbl_8053FF20;
                y = lbl_8053FF1C;
                x0 += x;
                y0 += y;
                x1 += x;
                y1 += y;
                break;
            }
            case 2: {
                f32 y, x;
                x = lbl_8053FF1C;
                y = lbl_8053FF18;
                x0 += x;
                y0 += y;
                x1 += x;
                y1 += y;
                break;
            }
            case 3: {
                f32 y, x;
                x = lbl_8053FF1C;
                y = lbl_8053FF20;
                x0 += x;
                y0 += y;
                x1 += x;
                y1 += y;
                break;
            }
        }
    }

    if (x1 - x0 > lbl_8053FF1C && y1 - y0 > lbl_8053FF1C) {
        x0 += self->mPos.x;
        y0 += self->mPos.y;
        x1 += self->mPos.x;
        y1 += self->mPos.y;
        hitTileAt(self, x0, y0);
        hitTileAt(self, x1, y0);
        hitTileAt(self, x1, y1);
        hitTileAt(self, x0, y1);
    }
}
