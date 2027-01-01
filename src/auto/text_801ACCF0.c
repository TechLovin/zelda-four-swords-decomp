// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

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

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0x68 - 0x28];
    /* 0x68 */ Mtx mGlobalRot;
    /* 0x98 */ u8 unk_0x98[0xF4 - 0x98];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x98 - 0x70];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x108 - 0x9C];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x11C - 0x118];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ u8 unk_0x23C[0x254 - 0x23C];
    /* 0x254 */ s32 unk_0x254; // set once the 'BLZE' actors are placed
    /* 0x258 */ u8 unk_0x258[0x294 - 0x258];
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ u8 unk_0x298[0x29C - 0x298];
    /* 0x29C */ JPABaseEmitter* mEmitters[2];
} UnkActor;

extern const s32 lbl_804689C0[4]; // emitter angle by direction
extern UnkRect lbl_804A31C8[4];   // area by direction
extern const f32 lbl_8053E7D0;    // 1.0f
extern const f32 lbl_8053E7E0;    // 1.5f
extern const f32 lbl_8053E7E4;

void fn_800EF008(s16 x, s16 y, s16 z, Mtx dst);
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2B20(UnkActor* self, s32 arg1);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
void* fn_801F856C(void); // actor manager
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u16 fn_8022461C(Vec3f* pos, s32 layer);
u8 fn_8022517C(Vec3f* pos, s32 layer);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void setGlobalRotation(JPABaseEmitter* emitter, s16 x, s16 y, s16 z) {
    fn_800EF008(x, y, z, emitter->mGlobalRot);
}

static inline void becomeInvalidEmitter(JPABaseEmitter* emitter) {
    emitter->mStatus |= 1;
    emitter->mMaxFrame = 1;
}

static inline void UnkActor_deleteEmitters(UnkActor* self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        JPABaseEmitter* emitter = self->mEmitters[i];

        if (emitter != NULL) {
            becomeInvalidEmitter(emitter);
            self->mEmitters[i] = NULL;
        }
    }
}

void fn_801ACCF0(UnkActor* self) {
    s32 j;
    s32 i;
    f32 stepY;
    f32 stepX;
    f32 scale = lbl_8053E7D0;

    if (self->unk_0x294 == 1) {
        scale = lbl_8053E7E0;
    }

    switch (self->mState) {
    case 12:
        self->mEmitters[0] = fn_8013CC50(self->mLayer, &self->mPos, 0x1AC, 1, 1, NULL, NULL, 1, scale);
        if (self->mEmitters[0] == NULL) {
            break;
        }
        self->mTimer = 8;
        self->mState = 13;
        /* fallthrough */
    case 13:
        if (self->mEmitters[0] != NULL) {
            s32 rotX = 0;

            if (self->mDirection == 2) {
                rotX = 0x4000;
            }
            fn_8013CB44(self->mEmitters[0], &self->mPos, 1, 1, 1);
            setGlobalRotation(self->mEmitters[0], rotX, lbl_804689C0[self->mDirection], -0x8000);
            fn_801F0E34(self, 0x30011, 0);
        }
        if (self->mTimer == 0) {
            Vec3f pos;

            UnkRect_set(&self->unk_0x060, scale * lbl_804A31C8[self->mDirection].left,
                        scale * lbl_804A31C8[self->mDirection].top, scale * lbl_804A31C8[self->mDirection].right,
                        scale * lbl_804A31C8[self->mDirection].bottom);
            fn_801F2B7C(self, self->unk_0x114, -1, 9);
            fn_801F2B20(self, 5);

            Vec3f_copy(&pos, &self->mPos);
            if (self->unk_0x254 == 0) {
                self->unk_0x254 = 1;
                stepX = lbl_8053E7E4 * (self->unk_0x060.right - self->unk_0x060.left);
                stepY = lbl_8053E7E4 * (self->unk_0x060.bottom - self->unk_0x060.top);
                pos.x = self->mPos.x + self->unk_0x060.left;
                for (i = 0; i < 8; i++) {
                    pos.y = self->mPos.y + self->unk_0x060.top;
                    for (j = 0; j < 8; j++) {
                        s32 type = fn_8022461C(&pos, self->mLayer);

                        if (type == 0x21 || fn_8022517C(&pos, self->mLayer) == 1) {
                            fn_801F9484(fn_801F856C(), 'BLZE', self->mLayer, &pos, 0xE0C0, -1, -1);
                        }
                        pos.y += stepY;
                    }
                    pos.x += stepX;
                }
            }
        }
        if (self->unk_0x108 <= 0) {
            for (i = 0; i < 2; i++) {
                if (self->mEmitters[i] != NULL) {
                    becomeInvalidEmitter(self->mEmitters[i]);
                    self->mEmitters[i] = NULL;
                }
            }
            self->unk_0x11C = 0;
        }
        break;
    }
}
