// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
} UnkStruct_80529DEC;

typedef struct UnkActor_801752D8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x23C - 0x18];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x260 - 0x240];
    /* 0x260 */ s32 mTimer;
    /* 0x264 */ u8 unk_0x264[0x2C0 - 0x264];
    /* 0x2C0 */ s32 mChildIds[4]; /* actor ids, -1 if none */
} UnkActor_801752D8;

/* the 'KETH' actor */
typedef struct UnkChild_801752D8 {
    /* 0x000 */ u8 unk_0x000[0x268];
    /* 0x268 */ s16 mAngle;
    /* 0x26A */ u8 unk_0x26A[0x270 - 0x26A];
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ u8 unk_0x274[0x280 - 0x274];
    /* 0x280 */ Vec3f unk_0x280; /* the parent's position */
} UnkChild_801752D8;

extern UnkStruct_80529DEC lbl_80529DEC;
extern const f32 lbl_8053DB4C;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_8023DE58(s32 player); /* the player's layer */

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline BOOL isPlayerLayer(s32 layer, s32 player) {
    return layer == fn_8023DE58(player);
}

static inline UnkChild_801752D8* getChild(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

void fn_801752D8(UnkActor_801752D8* self) {
    s32 created;
    s32 i;
    s32 count;
    s32 id;
    s32 layer;

    if (self->mLayer >= 8 && self->unk_0x23C == 1 && lbl_80529DEC.unk_0x118 == 6) {
        count = 0;
        for (i = 0; i < 4; i++) {
            id = self->mChildIds[i];
            if (id < 0) {
                count++;
            } else {
                UnkChild_801752D8* child = getChild(id);

                if (child == NULL) {
                    self->mChildIds[i] = -1;
                    count++;
                } else {
                    Vec3f pos;

                    Vec3f_copy(&pos, &self->mPos);
                    Vec3f_set(&child->unk_0x280, pos.x, pos.y, pos.z);
                    self->mTimer = 900;
                }
            }
        }

        if (self->mTimer == 0 && count == 4) {
            layer = self->mLayer;
            if (layer == fn_8023DE58(0)) {
                created = 0;
                for (i = 0; i < 4; i++) {
                    self->mChildIds[i] = fn_801F9484(fn_801F856C(), 'KETH', self->mLayer, &self->mPos, 4, -1, -1);
                    id = self->mChildIds[i];
                    if (id >= 0) {
                        UnkChild_801752D8* child = getChild(id);

                        if (child != NULL) {
                            created++;
                            child->mAngle = i * 0x4000;
                            child->unk_0x270 = lbl_8053DB4C;
                            if (created >= 4) {
                                self->mTimer = 900;
                            }
                        }
                    }
                }
            }
        }
    }
}
