// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct UnkEmitterCallback {
    /* 0x00 */ void* vtable;
    /* 0x04 */ Vec3f mPos;
} UnkEmitterCallback;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; /* by layer */
} UnkScene;

typedef struct UnkPlayer {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x344 - 0x14];
    /* 0x0344 */ Vec3f mVelocity;
    /* 0x0350 */ u8 unk_0x0350[0x368 - 0x350];
    /* 0x0368 */ Vec3f unk_0x368;
    /* 0x0374 */ u8 unk_0x0374[0x3B4 - 0x374];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x3FA - 0x3B8];
    /* 0x03FA */ u8 mAnimTimer;
    /* 0x03FB */ u8 mAnimFrame;
    /* 0x03FC */ u8 unk_0x03FC[0x11AC - 0x3FC];
    /* 0x11AC */ s32 unk_0x11AC;
    /* 0x11B0 */ u8 unk_0x11B0[0x1354 - 0x11B0];
    /* 0x1354 */ JPABaseEmitter* unk_0x1354;
    /* 0x1358 */ JPABaseEmitter* unk_0x1358; /* on tile type 0x39 */
    /* 0x135C */ u8 unk_0x135C[0x1398 - 0x135C];
    /* 0x1398 */ UnkEmitterCallback unk_0x1398;
    /* 0x13A8 */ UnkEmitterCallback unk_0x13A8;
} UnkPlayer;

extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_8054036C;

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                            f32 scale);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
f32 fn_8022C76C(s32 index);                   /* y input */
f32 fn_8022C82C(s32 index);                   /* x input */
u8 fn_802466B4(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_80268B3C(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
u8 fn_802DEBF8(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u8 isLayerUnk131DF(s32 layer) {
    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
}

static inline void JPABaseEmitter_becomeInvalidEmitter(JPABaseEmitter* emitter) {
    emitter->mFlags |= 1;
    emitter->mMaxFrame = 1;
}

void fn_80281A90(UnkPlayer* self) {
    if (self->mAnimTimer >= 5 && fn_802466B4(self) && !fn_802DEBF8() && fn_80251AEC(self, 9)) {
        self->unk_0x11AC = 4;
    }

    self->mPos.x += self->mVelocity.x;
    self->mPos.x += fn_8022C82C(self->mIndex);
    if (!isLayerUnk131DF(self->mLayer) || fn_8022461C(&self->mPos, self->mLayer) != 2) {
        self->mPos.y += self->mVelocity.y;
        self->mPos.y -= fn_8022C76C(self->mIndex);
    }
    self->unk_0x368.x = lbl_80540360;
    self->unk_0x368.y = lbl_80540360;
    self->unk_0x368.z = lbl_80540360;

    if (self->mAnimTimer < 4) {
        self->mAnimFrame = 0;
    } else if (self->mAnimTimer < 8) {
        self->mAnimFrame = 1;
    } else if (self->mAnimTimer < 11) {
        self->mAnimFrame = 2;
    } else if (self->mAnimTimer < 14) {
        self->mAnimFrame = 3;
    } else if (self->mAnimTimer < 17) {
        self->mAnimFrame = 4;
    } else if (self->mAnimTimer < 20) {
        self->mAnimFrame = 5;
    } else {
        self->mAnimFrame = 5;
        fn_80251AEC(self, 0);
    }
    self->mAnimTimer++;
    fn_80268B3C(self);

    if (self->mPos.z <= lbl_80540360) {
        if (fn_8022461C(&self->mPos, self->mLayer) == 0x39) {
            if (self->unk_0x1358 == NULL) {
                self->unk_0x1358 = fn_8013CC50(self->mLayer, &self->mPos, 0x3D4, 0, -1, &self->unk_0x13A8, NULL, 1,
                                               lbl_8054036C);
            } else {
                fn_8013CB44(self->unk_0x1358, &self->mPos, 0, -1, 1);
            }
            if (self->unk_0x1354 != NULL) {
                JPABaseEmitter_becomeInvalidEmitter(self->unk_0x1354);
                self->unk_0x1354 = NULL;
            }
        } else {
            if (self->unk_0x1354 == NULL) {
                self->unk_0x1354 = fn_8013CC50(self->mLayer, &self->mPos, 0x3D3, 0, -1, &self->unk_0x1398, NULL, 1,
                                               lbl_8054036C);
            } else {
                fn_8013CB44(self->unk_0x1354, &self->mPos, 0, -1, 1);
            }
            if (self->unk_0x1358 != NULL) {
                JPABaseEmitter_becomeInvalidEmitter(self->unk_0x1358);
                self->unk_0x1358 = NULL;
            }
        }
    }
}
