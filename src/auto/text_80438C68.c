// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x1A0];
    /* 0x1A0 */ u32 mType; /* four-character code */
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x24F];
    /* 0x24F */ u8 unk_0x24F;
} UnkStruct_80529DEC;

typedef struct UnkStruct_80438E10 {
    /* 0x00 */ u8 unk_0x0[0x38];
    /* 0x38 */ s32 unk_0x38;
    /* 0x3C */ s32 unk_0x3C;
    /* 0x40 */ u8 unk_0x40;
    /* 0x41 */ u8 unk_0x41;
    /* 0x42 */ u8 unk_0x42;
    /* 0x44 */ s32 unk_0x44; /* id of the 'TNGL' actor */
    /* 0x48 */ s32 unk_0x48; /* its parameters */
    /* 0x4C */ f32 unk_0x4C;
    /* 0x50 */ f32 unk_0x50;
    /* 0x54 */ s16 unk_0x54;
    /* 0x56 */ s16 unk_0x56;
    /* 0x58 */ u8 unk_0x58; /* state */
    /* 0x59 */ u8 unk_0x59; /* result, 0xFF while there is none */
    /* 0x5A */ u8 unk_0x5A;
    /* 0x5B */ u8 unk_0x5B[0x2];
    /* 0x5D */ u8 unk_0x5D;
    /* 0x5E */ u8 unk_0x5E;
    /* 0x5F */ u8 unk_0x5F;
} UnkStruct_80438E10;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern void* lbl_8053AF80;

UnkActorManager* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(UnkActorManager* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_8022ADB0(void);
void fn_8022ADE4(void);
s32 fn_8022EA0C(s32 index);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_802B7CD8(UnkActor* self);
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 arg1, s32 arg2, s32 arg3);
void fn_80458F9C(void* self, u32 fadeCount);

static inline s32 getCount(const UnkActorManager* self) { return self->mCount; }

static inline s32 spawnActor(s32 type, s32 layer, const Vec3f* pos, s32 params) {
    return fn_801F9484(fn_801F856C(), type, layer, pos, params, -1, -1);
}

static inline void endDeth(UnkActor* deth) {
    if (deth != NULL) {
        fn_802B7CD8(deth);
    }
}

static inline UnkActor* getDeth(s32 index) {
    UnkActor* actor = fn_801F856C()->mActors[index];

    if (actor != NULL && actor->mType == 'DETH') {
        return actor;
    }
    return NULL;
}

void fn_80438C68(UnkStruct_80438E10* self) {
    switch (self->unk_0x58) {
        case 0:
            if (self->unk_0x44 == -1) {
                self->unk_0x44 = spawnActor('TNGL', fn_8023DE58(0), fn_8023E724(fn_8022EA0C(0)), self->unk_0x48);
                self->unk_0x5F = fn_8022ADB0();
                if (self->unk_0x5F == 0) {
                    fn_8022ADE4();
                }
            }
            if (self->unk_0x44 > 0) {
                self->unk_0x58 = 1;
                self->unk_0x59 = 0xFF;
            }
            break;
        case 1:
            switch (self->unk_0x59) {
                case 0:
                    self->unk_0x58 = 2;
                    break;
                case 1:
                case 2: {
                    s32 count;
                    s32 i;

                    fn_8043D67C(lbl_8053AED0, 0x33A, 0, lbl_80529DEC.unk_0x24F);
                    self->unk_0x38++;
                    self->unk_0x58 = 3;
                    self->unk_0x40 = 5;
                    fn_80458F9C(lbl_8053AF80, 20);
                    count = getCount(fn_801F856C());
                    for (i = 0; i < count; i++) {
                        UnkActor* actor = fn_801F856C()->mActors[i];

                        if (actor != NULL && actor->mType == 'DETH') {
                            endDeth(actor);
                        }
                    }
                    break;
                }
            }
            break;
    }
}
