// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct TBox2f {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} TBox2f; /* size = 0x10 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ TBox2f mHitBox;
    /* 0x070 */ u8 unk_0x070[0xF8 - 0x70];
    /* 0x0F8 */ s32 unk_0x0F8;
    /* 0x0FC */ u8 unk_0x0FC[0x108 - 0xFC];
    /* 0x108 */ s32 mHealth;
    /* 0x10C */ u8 unk_0x10C[0x110 - 0x10C];
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ u8 unk_0x114[0x118 - 0x114];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x164 - 0x11C];
    /* 0x164 */ u8 unk_0x164;
    /* 0x165 */ u8 unk_0x165[0x168 - 0x165];
    /* 0x168 */ s32 unk_0x168;
    /* 0x16C */ u8 unk_0x16C[0x195 - 0x16C];
    /* 0x195 */ u8 unk_0x195;
    /* 0x196 */ u8 unk_0x196[0x198 - 0x196];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ s32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x1DC - 0x1A4];
    /* 0x1DC */ u8 unk_0x1DC[0x230 - 0x1DC]; /* see fn_801EAC54 */
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState; /* set by fn_801D9C58 */
    /* 0x24C */ u8 unk_0x24C[0x33F - 0x24C];
    /* 0x33F */ u8 unk_0x33F; /* number of hits taken */
} UnkActor;

extern u8 lbl_8053F1C8;
extern const f32 lbl_8053F388; /* 1.0f */
extern const f32 lbl_8053F38C; /* 0.0f */
extern const f32 lbl_8053F3A4; /* -40.0f */
extern const f32 lbl_8053F3A8; /* -16.0f */
extern const f32 lbl_8053F3AC;
extern const f32 lbl_8053F3B0;
extern const f32 lbl_8053F3C4;
extern const f32 lbl_8053F3CC;
extern const f64 lbl_8053F3D0;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801CB538(u32 layer, const Vec3f* pos, s32 arg2, s32 arg3);
void fn_801D9C58(UnkActor* self, u32 state);
void fn_801E62D4(UnkActor* self);
u8 fn_801EAC54(void* self, s32 id);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F37AC(UnkActor* self, s32 damage, const Vec3f* pos, s32 arg3, s32 type, s32 attacker);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F82CC(void* manager, UnkActor* self, u8 arg2, f32 maxHeightDiff); /* id of an overlapping actor, or -1 */
void* fn_801F856C(void); /* actor manager */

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

static inline void TBox2f_set(TBox2f* self, f32 x0, f32 y0, f32 x1, f32 y1) {
    self->x0 = x0;
    self->y0 = y0;
    self->x1 = x1;
    self->y1 = y1;
}

static inline u8 UnkActor_isInState4_6_7(UnkActor* self) {
    u8 result = FALSE;

    switch (self->mState) {
        case 4:
        case 6:
        case 7:
            result = TRUE;
            break;
    }
    return result;
}

/* can the bomb or fire hurt it in its state? */
static inline u8 UnkActor_isHurtBy(UnkActor* self, UnkActor* other) {
    u8 result;

    switch (other->mType) {
        case 'SWBM':
        case 'FIRE':
            break;
        default:
            return FALSE;
    }
    if (self->mState == 17) {
        return TRUE;
    }
    result = FALSE;
    if (other->mVelocity.z > lbl_8053F38C) {
        return result;
    }
    switch (self->mState) {
        case 12:
            result = TRUE;
            break;
        case 11:
        case 13:
        case 14:
            if (other->mVelocity.z < lbl_8053F38C) {
                result = TRUE;
            } else if (self->mFlags & 0x2000) {
                if (other->mVelocity.x < lbl_8053F3D0) {
                    result = TRUE;
                }
            } else if (other->mVelocity.x > lbl_8053F3D0) {
                result = TRUE;
            }
            break;
    }
    return result;
}
