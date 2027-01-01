// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size: 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x94 - 0x70];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xD8 - 0x96];
    /* 0x0D8 */ s32 unk_0x0D8;
    /* 0x0DC */ s32 unk_0x0DC;
    /* 0x0E0 */ u8 unk_0x0E0[0xF8 - 0xE0];
    /* 0x0F8 */ s32 unk_0x0F8;
    /* 0x0FC */ u8 unk_0x0FC[0x110 - 0xFC];
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ u8 unk_0x114[0x164 - 0x114];
    /* 0x164 */ u8 unk_0x164;
    /* 0x165 */ u8 unk_0x165[0x168 - 0x165];
    /* 0x168 */ s32 unk_0x168;
    /* 0x16C */ u8 unk_0x16C[0x195 - 0x16C];
    /* 0x195 */ u8 unk_0x195;
    /* 0x196 */ u8 unk_0x196[0x198 - 0x196];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; /* state */
    /* 0x24C */ u8 unk_0x24C[0x254 - 0x24C];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x448 - 0x258];
    /* 0x448 */ u8 unk_0x448[0x52C - 0x448]; /* see fn_80217A74 */
    /* 0x52C */ u8 unk_0x52C[0x5CC - 0x52C]; /* see fn_801D6D38 */
    /* 0x5CC */ u8 unk_0x5CC; /* bombs needed for state 6 */
    /* 0x5CD */ u8 unk_0x5CD; /* bombs taken */
} UnkActor;

extern const f32 lbl_8053F530; /* 0.0f */
extern const f32 lbl_8053F54C;
extern const f32 lbl_8053F550;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F82CC(void* manager, UnkActor* self, u8 arg2, f32 maxHeightDiff); /* id of an overlapping actor, or -1 */
u8 fn_801F37AC(UnkActor* self, s32 damage, const Vec3f* pos, s32 arg3, s32 type, s32 attacker);
void fn_801D63D0(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_801E4D54(UnkActor* self);
void fn_80217A74(void* self);
void fn_801F3128(UnkActor* actor, Vec2f* center);
void fn_801D6D38(void* self, const Vec2f* direction);
void fn_801D5D84(UnkActor* self, s32 state); /* changes the state */

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Vec2f_set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void UnkRect_scale(UnkRect* rect, f32 scale) {
    rect->left *= scale;
    rect->top *= scale;
    rect->right *= scale;
    rect->bottom *= scale;
}

/* whether the actor can be hit in its current state */
static inline u8 isHittableState(const UnkActor* self) {
    u8 result = TRUE;

    switch (self->unk_0x248) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            result = FALSE;
            break;
    }
    return result;
}

u8 fn_801E4094(UnkActor* self) {
    u8 result = FALSE;

    if (isHittableState(self) && !(self->unk_0x230 & 0x2000)) {
        f32 left;
        f32 top;
        f32 right;
        f32 bottom;

        right = self->unk_0x060.right;
        left = self->unk_0x060.left;
        if (right - left > lbl_8053F530) {
            bottom = self->unk_0x060.bottom;
            top = self->unk_0x060.top;
            if (bottom - top > lbl_8053F530) {
                s32 id;

                self->unk_0x060.left *= lbl_8053F54C;
                self->unk_0x060.top *= lbl_8053F54C;
                self->unk_0x060.right *= lbl_8053F54C;
                self->unk_0x060.bottom *= lbl_8053F54C;
                id = fn_801F82CC(fn_801F856C(), self, self->unk_0x195, lbl_8053F550);
                self->unk_0x060.left = left;
                self->unk_0x060.top = top;
                self->unk_0x060.right = right;
                self->unk_0x060.bottom = bottom;

                if (id >= 0 && id != self->mId) {
                    UnkActor* bomb = fn_801F666C(fn_801F856C(), id);

                    if (bomb != NULL && bomb->mType == 'HBMB' && bomb->unk_0x094 == 1) {
                        Vec3f pos;

                        Vec3f_copy(&pos, &self->mPos);
                        Vec3f_subFrom(&pos, &bomb->mVelocity);
                        result = fn_801F37AC(self, 0, &pos, 2, bomb->unk_0x168, bomb->unk_0x110);
                        if (result) {
                            Vec2f center;
                            Vec2f direction;

                            bomb->unk_0x164 = 1;
                            self->unk_0x0F8 = 0;
                            Vec3f_set(&self->mVelocity, lbl_8053F530, lbl_8053F530, lbl_8053F530);
                            self->unk_0x0D8 = 180;
                            self->unk_0x0DC = 180;
                            self->unk_0x254 = lbl_8053F530;
                            fn_801D63D0(self);
                            fn_801F0E34(self, 0x40005, 0);
                            fn_801E4D54(self);
                            fn_80217A74(self->unk_0x448);
                            fn_801F3128(self, &center);
                            direction.x = center.x - bomb->mPos.x;
                            direction.y = center.y - (bomb->mPos.y - bomb->mPos.z);
                            fn_801D6D38(self->unk_0x52C, &direction);
                            self->unk_0x5CD++;
                            if (self->unk_0x5CD >= self->unk_0x5CC) {
                                fn_801D5D84(self, 6);
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
