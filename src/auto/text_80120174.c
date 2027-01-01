// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

// List of actor ids, see text_80131EC0.c
typedef struct JSUPtrList JSUPtrList;

// Returned by fn_801283E8, see text_801283E8.c
typedef struct UnkActorList UnkActorList;

extern const f32 lbl_8053C964; /* 0.0f */
extern const f32 lbl_8053C974; /* 0.5f */
extern const f32 lbl_8053C978; /* 3.0f */
extern s32 lbl_80539F30;       /* actor id, -1 when there is none */

#pragma cplusplus on
// Same object as in text_801210A0.c and text_80124CA8.c
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual s32 getFlagIndex();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 unk_0x11F[0x230 - 0x11F];
    /* 0x230 */ u8 anim[0x330 - 0x230]; /* AnimPlayer */
    /* 0x330 */ u8 unk_0x330;
    /* 0x331 */ u8 unk_0x331;
    /* 0x332 */ u8 unk_0x332[0x35C - 0x332];
    /* 0x35C */ s32 mRailId; /* current rail */
    /* 0x360 */ u8 unk_0x360[0x3C4 - 0x360];
    /* 0x3C4 */ u8 unk_0x3C4;
    /* 0x3C5 */ u8 unk_0x3C5[0x3C8 - 0x3C5];
    /* 0x3C8 */ s32 unk_0x3C8;
    /* 0x3CC */ s32 unk_0x3CC;
    /* 0x3D0 */ s32 mOtherRailId;
};

extern "C" {
s32 fn_80121D68(UnkActor* self);
void fn_80121FA8(UnkActor* self);
void fn_8012202C(UnkActor* self);
void fn_801220C4(UnkActor* self);
s32 fn_8012285C(UnkActor* self); /* a player's index */
s32 fn_80123E80(UnkActor* self, s32 state);
void fn_80127E20(UnkActorList* list, const Vec3f* pos);
void fn_80127ED8(UnkActorList* list, const Vec3f* pos);
UnkActorList* fn_801283E8(void);
void fn_80131EE4(JSUPtrList* self);
JSUPtrList* fn_80131F0C(void);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F3668(UnkActor* self);
UnkActor* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
s32 fn_801F7A08(void* manager, u32 type);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_80230CFC(s32 index); /* the player's direction */
UnkScene* fn_802D6A9C(void);
void fn_802D8050(UnkScene* self, s32 index, u8 set, u8 value);
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

// Same as in text_8011F5C0.c
static inline void setFlag(s32 flag, u8 set) {
    fn_802D8050(fn_802D6A9C(), flag, set, 0xFF);
}

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 fastSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053C964) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_8053C974 * guess * (lbl_8053C978 - x * (guess * guess)));
}

static inline f32 getDistanceXY(const Vec3f* a, const Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return fastSqrt(square(dx) + square(dy));
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80120174(UnkActor* self, s32 state) {
    self->unk_0x330 = FALSE;

    switch (state) {
        case 0:
            self->unk_0x330 = TRUE;
            fn_801D22DC((AnimPlayer*)self->anim, 7, 2, 0);
            break;
        case 2:
            self->unk_0x3C8 = 0;
            self->unk_0x330 = TRUE;
            fn_801220C4(self);
            break;
        case 3:
            self->unk_0x330 = TRUE;
            break;
        case 4:
            self->unk_0x331 = FALSE;
            break;
        case 5: {
            self->unk_0x330 = TRUE;
            s32 layer = self->mLayer;
            if (UnkScene_getUnk131DF(fn_802D6A9C(), layer)) {
                fn_801D22DC((AnimPlayer*)self->anim, 6, 2, 0);
            } else {
                fn_801D22DC((AnimPlayer*)self->anim, 7, 2, 0);
            }
            break;
        }
        case 7:
            self->unk_0x11E = TRUE;
            break;
        case 8: {
            fn_801F3668(self);
            u32 params = self->mParams;
            params |= 4;
            params |= fn_8012285C(self) << 3;
            fn_801F9484(fn_801F856C(), 'FAZR', self->mLayer, &self->mPos, params, -1, -1);
            break;
        }
        case 9:
            fn_8012202C(self);
            break;
        case 10:
            fn_80121FA8(self);
            fn_801D22DC((AnimPlayer*)self->anim, 2, 2, 0);
            break;
        case 11:
            fn_801D22DC((AnimPlayer*)self->anim, fn_80230CFC(fn_8012285C(self)), 2, 0);
            break;
        case 12:
            fn_801D22DC((AnimPlayer*)self->anim, fn_80230CFC(fn_8012285C(self)), 2, 0);
            break;
        case 13: {
            Vec3f otherRailPos;
            Vec3f railPos;

            Vec3f_copy(&railPos, &self->mPos);
            Vec3f_copy(&otherRailPos, &self->mPos);

            s32 id = fn_801F7A08(fn_801F856C(), 'RAIL');
            while (id != -1) {
                UnkActor* rail = fn_801F666C(fn_801F856C(), id);
                if (rail == 0) {
                    break;
                }
                s32 railId = (rail->mParams >> 8) & 0xFF;
                if (railId == self->mRailId) {
                    Vec3f_copy(&railPos, &rail->mPos);
                } else if (railId == self->mOtherRailId) {
                    Vec3f_copy(&otherRailPos, &rail->mPos);
                }
                id = fn_801F78F4(fn_801F856C(), 'RAIL', id);
            }

            f32 distance = getDistanceXY(&self->mPos, &railPos);
            f32 otherDistance = getDistanceXY(&self->mPos, &otherRailPos);
            if (distance > otherDistance) {
                if (self->unk_0x3C4) {
                    fn_80127ED8(fn_801283E8(), &otherRailPos);
                } else {
                    fn_80127E20(fn_801283E8(), &otherRailPos);
                }
                self->mRailId = self->mOtherRailId;
            } else {
                if (self->unk_0x3C4) {
                    fn_80127ED8(fn_801283E8(), &railPos);
                } else {
                    fn_80127E20(fn_801283E8(), &railPos);
                }
            }
            fn_80121D68(self);
            fn_801220C4(self);
            break;
        }
        case 14:
            self->unk_0x3C8 = 0;
            break;
        case 15: {
            s32 flag = self->getFlagIndex();
            fn_802D8050(fn_802D6A9C(), flag, TRUE, 0xFF);
            self->unk_0x11E = FALSE;
            self->unk_0x11D = FALSE;
            self->unk_0x11C = FALSE;
            lbl_80539F30 = -1;
            fn_80131EE4(fn_80131F0C());
            break;
        }
    }
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C964);
    fn_80123E80(self, state);
}
#pragma cplusplus reset
