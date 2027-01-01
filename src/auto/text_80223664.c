// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x38];
} AnimPlayer; // size 0x38

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x3C;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ s32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x270 - 0x250];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2B8 - 0x2A8];
    /* 0x2B8 */ JPABaseEmitter* unk_0x2B8;
    /* 0x2BC */ void* unk_0x2BC; /* released by fn_801EE434 */
    /* 0x2C0 */ void* unk_0x2C0; /* released by fn_801EE434 */
} UnkActor;

extern const f32 lbl_8053FE70;
extern const f32 lbl_8053FF1C; /* 0.0f */

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
UnkStruct_8053AB10_0x28* fn_8013C824(void);
s32 fn_801CD30C(s32 direction); /* next direction when turning */
void fn_801CDC8C(void* self, u32 soundId);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801EE434(void* arg0);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_802212AC(UnkActor* self);
void fn_80221334(UnkActor* self);
void fn_80221408(UnkActor* self);
void fn_8022149C(UnkActor* self, s32 state);
void fn_802216E8(UnkActor* self, s32 duration);
void fn_802238CC(UnkActor* self);
void fn_80223AD8(UnkActor* self, s32 state);
u16 fn_8022461C(Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_80224B88(Vec3f* pos, s32 layer);
u8 fn_80224E88(Vec3f* pos, s32 layer);

void fn_80223664(UnkActor* self, u8 arg1) {
    switch (self->mState) {
        case 0:
            fn_80221408(self);
            break;
        case 1:
            fn_80221334(self);
            break;
        case 2:
            fn_802212AC(self);
            break;
        case 3:
            if (self->mTimer >= 120) {
                fn_80223AD8(self, 5);
            }
            break;
        case 4:
            fn_802216E8(self, 120);
            if (self->mPos.z <= lbl_8053FF1C) {
                if (self->mFlags & 0x2000) {
                    fn_80223AD8(self, 5);
                } else {
                    self->unk_0x3C.z = lbl_8053FE70;
                }
            }
            break;
        case 5: {
            u32 soundId = 0x400E7;

            if (fn_8022461C(&self->mPos, self->mLayer) == 0x39) {
                soundId = 0x400E8;
            } else if (fn_80224B88(&self->mPos, self->mLayer)) {
                soundId = 0x400E9;
            } else if (fn_80224E88(&self->mPos, self->mLayer)) {
                soundId = 0x400EA;
            }
            fn_801F0E34(self, soundId, 0);
            fn_802238CC(self);
            if (self->mTimer > 1 && arg1) {
                fn_801EE434(self->unk_0x2BC);
                fn_801EE434(self->unk_0x2C0);
                self->unk_0x2BC = NULL;
                self->unk_0x2C0 = NULL;
                fn_80223AD8(self, 6);
            }
            break;
        }
        case 6:
            if (self->mTimer > 1 && self->mPos.z <= lbl_8053FF1C) {
                fn_80223AD8(self, 7);
            }
            break;
        case 7:
            if (self->mTimer >= 123) {
                if (self->unk_0x2B8 != NULL) {
                    JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                    fn_800EC240(manager, self->unk_0x2B8);
                    self->unk_0x2B8 = NULL;
                }
                fn_801CDC8C(self, 0x4000E);
                fn_80223AD8(self, 8);
            } else if (self->mTimer % 6 == 0) {
                self->mDirection = fn_801CD30C(self->mDirection);
                fn_801D22DC(&self->mAnim, self->mDirection, 0, 0);
            }
            break;
        case 8:
            if (self->mTimer >= 30) {
                fn_8022149C(self, 1);
            }
            break;
    }
}
