// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox mHitBox; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x98 - 0x96];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xD8 - 0x9C];
    /* 0x0D8 */ s32 unk_0x0D8;
    /* 0x0DC */ u8 unk_0x0DC[0x108 - 0xDC];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x238 - 0x118];
    /* 0x238 */ s32 mTargetId;
    /* 0x23C */ s32 unk_0x23C;
} UnkActor;

extern Vec2f lbl_804A0AD8[4];  /* position offset per direction */
extern UnkBox lbl_804A0B10[8]; /* hit box per direction, 4-7: second set */
extern const f32 lbl_8053DAC0;
extern const f32 lbl_8053DAC8;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801EF510(UnkActor* self);
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
void fn_80230FD0(s32 index, s32 arg1);
u8 fn_80235448(s32 player);
u8 fn_80237948(s32 index, Vec2f* pos);

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void UnkBox_getCenter(const UnkBox* self, Vec2f* center) {
    center->x = 0.5f * (self->left - self->right) + self->right;
    center->y = 0.5f * (self->top - self->bottom) + self->bottom;
}

static inline void UnkBox_move(UnkBox* self, f32 x, f32 y) {
    self->left += x;
    self->top += y;
    self->right += x;
    self->bottom += y;
}

static inline void UnkBox_getMoved(const UnkBox* self, UnkBox* out, f32 x, f32 y) {
    UnkBox_set(out, self->left, self->top, self->right, self->bottom);
    UnkBox_move(out, x, y);
}

static inline void getHitCenter(const UnkActor* self, Vec2f* center) {
    UnkBox box;

    UnkBox_getMoved(&self->mHitBox, &box, self->mPos.x, self->mPos.y);
    UnkBox_getCenter(&box, center);
}

void fn_80174220(UnkActor* self) {
    Vec3f savedPos;
    s32 type = self->mParams & 0xFF;
    s32 direction = self->mDirection;
    s32 index = direction;

    if (type == 8 && self->unk_0x23C != 0) {
        index = direction + 4;
    }
    if (index < 4) {
        Vec3f_copy(&savedPos, &self->mPos);
        self->mPos.x += lbl_804A0AD8[direction].x;
        self->mPos.y += lbl_804A0AD8[self->mDirection].y;
    }
    UnkBox_set(&self->mHitBox, lbl_804A0B10[index].left, lbl_804A0B10[index].top, lbl_804A0B10[index].right,
               lbl_804A0B10[index].bottom);

    if (self->unk_0x094 == 0 || self->unk_0x094 == 2) {
        UnkActor* target;
        s32 id;
        s32 i;

        id = self->mTargetId;
        if (id >= 0) {
            target = fn_801F666C(fn_801F856C(), id);
            if (target != NULL && target->unk_0x0D8 == 0) {
                if (self->unk_0x094 == 0) {
                    fn_801F2B7C(self, self->unk_0x114, -1, 1);
                } else {
                    fn_801F2B7C(self, 4, -1, 3);
                }
            }
        }
        self->unk_0x108 = 10000;
        fn_801EF510(self);
        for (i = 0; i < 4; i++) {
            s32 player = fn_801F285C(self, NULL, NULL, 1, i);

            if (player >= 0 && !fn_80235448(player)) {
                Vec2f center;

                getHitCenter(self, &center);
                if (fn_80237948(player, &center)) {
                    fn_80230FD0(player, 0x20002);
                    id = self->mTargetId;
                    if (id >= 0) {
                        target = fn_801F666C(fn_801F856C(), id);
                        if (target != NULL) {
                            target->unk_0x094 = player + 1;
                            fn_8013CC50(self->mLayer, &self->mPos, 0x473, 0, 1, NULL, NULL, 1, lbl_8053DAC0);
                            fn_8013CC50(self->mLayer, &self->mPos, 0x474, 0, 1, NULL, NULL, 1, lbl_8053DAC0);
                        }
                    }
                }
            }
        }
    }
    Vec3f_copy(&self->mPos, &savedPos);
}
