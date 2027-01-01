// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x60;
    /* 0x070 */ u8 unk_0x070[0x114 - 0x70];
    /* 0x114 */ s32 unk_0x114;
} UnkActor;

extern const f32 lbl_8053F740; // 0.0f
extern const f32 lbl_8053F748; // 32.0f
extern const f32 lbl_8053F74C; // 0.5f

void fn_801CD0D0(const Vec3f* pos, Vec3f* result);
u8 fn_8022D75C(s32 index);
u8 fn_8022E438(s32 index, s32 otherIndex);
u8 fn_80238548(s32 index, s32 arg1, Vec2f* pos, s32 arg3);
u8 fn_8023B190(s32 index, const UnkRect* rect, s32 layer);
s32 fn_8023DE58(s32 player); /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void UnkRect_getCenter(const UnkRect* self, Vec2f* center) {
    Vec2f_set(center, lbl_8053F74C * (self->left - self->right) + self->right,
              lbl_8053F74C * (self->top - self->bottom) + self->bottom);
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

/* same as fn_801F2740 */
static inline s32 getTouchingPlayers(UnkActor* self, s32 player) {
    s32 layer;
    u8 mask = 0;
    s32 i;
    UnkRect rect;

    UnkRect_set(&rect, self->unk_0x60.left + self->mPos.x, self->unk_0x60.top + self->mPos.y - self->mPos.z,
                self->unk_0x60.right + self->mPos.x, self->unk_0x60.bottom + self->mPos.y - self->mPos.z);

    for (i = 0; i < 4; i++) {
        if (i != player) {
            layer = self->mLayer;
            if ((UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0 ||
                 !(__fabsf(self->mPos.z - fn_8023E724(i)->z) > lbl_8053F748)) &&
                !fn_8022E438(i, player) && !fn_8022D75C(i) && fn_8023B190(i, &rect, self->mLayer)) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

/* same as fn_801F3128 */
static inline void getCenter(UnkActor* self, Vec2f* center) {
    UnkRect moved;

    UnkRect_set(&moved, self->unk_0x60.left + self->mPos.x, self->unk_0x60.top + self->mPos.y - self->mPos.z,
                self->unk_0x60.right + self->mPos.x, self->unk_0x60.bottom + self->mPos.y - self->mPos.z);
    UnkRect_getCenter(&moved, center);
}

/* same as fn_801F329C */
static inline u8 isPlayerOnOtherLayer(UnkActor* self, s32 player) {
    u8 result = FALSE;

    if (fn_8023DE58(player) < 8 && self->mLayer == 8) {
        result = TRUE;
    }
    return result;
}

s32 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3) {
    s32 mask = getTouchingPlayers(self, arg2);
    s32 i;

    if (mask) {
        Vec2f center;

        getCenter(self, &center);
        for (i = 0; i < 4; i++) {
            if (mask & (1 << i)) {
                Vec2f pos;

                if (isPlayerOnOtherLayer(self, i)) {
                    Vec3f result;
                    Vec3f worldPos;

                    Vec3f_set(&worldPos, center.x, center.y, lbl_8053F740);
                    fn_801CD0D0(&worldPos, &result);
                    Vec2f_set(&pos, result.x, result.y);
                } else {
                    Vec2f_set(&pos, center.x, center.y);
                }
                if (arg1 == -100) {
                    arg1 = self->unk_0x114;
                }
                fn_80238548(i, arg1, &pos, arg3);
            }
        }
    }
    return mask;
}
