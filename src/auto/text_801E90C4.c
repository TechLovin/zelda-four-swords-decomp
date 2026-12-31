// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* mEmitterManager;
} UnkStruct_8053AB10_0x28;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x94 - 0x18];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; // state
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x3B8 - 0x250];
    /* 0x3B8 */ s32 unk_0x3B8; // actor id
    /* 0x3BC */ u8 unk_0x3BC[0x3C0 - 0x3BC];
    /* 0x3C0 */ JPABaseEmitter* unk_0x3C0;
} UnkActor;

typedef struct UnkStruct_801E6EAC UnkStruct_801E6EAC;

extern const f32 lbl_8053F600;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
void fn_801E6EAC(UnkStruct_801E6EAC* self);
void fn_801E9224(UnkActor* self);
void fn_801EE434(JPABaseEmitter* emitter);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);

void fn_801E90C4(UnkActor* self) {
    switch (self->unk_0x248) {
        case 2:
            break;
        case 0: {
            u32 bit = self->unk_0x094;

            if (bit != 0 && fn_802D800C(fn_802D6A9C(), bit)) {
                self->unk_0x230 |= 0x2000;
                if (self->unk_0x3C0 != NULL) {
                    JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
                    fn_800EC240(manager, self->unk_0x3C0);
                }
                self->unk_0x3C0 = fn_8013CC50(self->mLayer, &self->mPos, 0x260, 0, -2, NULL, NULL, 1, lbl_8053F600);
                self->unk_0x24C = 0;
                self->unk_0x248 = 1;
            }
            break;
        }
        case 1:
            fn_801E9224(self);
            fn_8013CB44(self->unk_0x3C0, &self->mPos, 0, -2, 1);
            fn_801F0E34(self, 0x3003E, 0);
            if (self->unk_0x230 & 0x4000) {
                s32 id = self->unk_0x3B8;

                if (id >= 0) {
                    UnkStruct_801E6EAC* actor = fn_801F666C(fn_801F856C(), id);

                    if (actor != NULL) {
                        fn_801E6EAC(actor);
                    }
                }
                self->unk_0x230 &= ~0x2000;
                fn_801EE434(self->unk_0x3C0);
                self->unk_0x3C0 = NULL;
                self->unk_0x24C = 0;
                self->unk_0x248 = 2;
            }
            break;
    }
}
