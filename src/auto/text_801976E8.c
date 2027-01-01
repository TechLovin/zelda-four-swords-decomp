// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

/* The actor of text_8019C500.c (vtable lbl_804A2944). */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x94 - 0x18];
    /* 0x094 */ u16 unk_0x094; /* color index */
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimers[4];
    /* 0x244 */ u8 unk_0x244[0x254 - 0x244];
    /* 0x254 */ s32 mFrame;
    /* 0x258 */ u8 unk_0x258[0x26C - 0x258];
    /* 0x26C */ f32 mTargetZ;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ Vec3f mTargetVelocity;
    /* 0x280 */ Vec3f unk_0x280;
    /* 0x28C */ u8 unk_0x28C[0x304 - 0x28C];
    /* 0x304 */ JPABaseEmitter* mEmitters[13];
} UnkActor;

extern u16 lbl_804A28FC[36]; /* effect ids, 6 per color */
extern s32 lbl_8053ABA0;
extern s32 lbl_8053ABA4;
extern const f32 lbl_8053E370; /* 1.0f */
extern const f32 lbl_8053E374; /* 0.3f */
extern const f32 lbl_8053E380; /* 255.0f */
extern const f32 lbl_8053E384; /* 10.0f */
extern const f32 lbl_8053E388; /* 0.0f */
extern const f32 lbl_8053E38C; /* 16.0f */
extern const f32 lbl_8053E390; /* 28.0f */
extern const f32 lbl_8053E394; /* 2.5f */

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
UnkStruct_8053AB10_0x28* fn_8013C824(void);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);

static inline void UnkActor_animate(UnkActor* self) {
    if (self->mTimers[0] == 0) {
        self->mTimers[0] = 9;
        self->mFrame++;
        if (self->mFrame > 5) {
            self->mFrame = 0;
        }
    }
}
