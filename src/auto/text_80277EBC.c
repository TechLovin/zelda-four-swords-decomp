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

typedef struct UnkActor_80277EBC {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_80277EBC;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x494];
    /* 0x0494 */ s32 unk_0x0494;
    /* 0x0498 */ u8 unk_0x0498;
    /* 0x0499 */ u8 unk_0x0499;
    /* 0x049A */ u8 unk_0x049A[0x2];
    /* 0x049C */ s32 unk_0x049C; /* actor id */
    /* 0x04A0 */ u8 unk_0x04A0[0xBA4 - 0x4A0];
    /* 0x0BA4 */ u8 unk_0x0BA4;
    /* 0x0BA5 */ u8 unk_0x0BA5[0xC00 - 0xBA5];
    /* 0x0C00 */ u8 unk_0x0C00;
    /* 0x0C01 */ u8 unk_0x0C01[0xCFC - 0xC01];
    /* 0x0CFC */ u8 unk_0x0CFC;
    /* 0x0CFD */ u8 unk_0x0CFD[0xD08 - 0xCFD];
    /* 0x0D08 */ s32 unk_0x0D08;
    /* 0x0D0C */ s32 unk_0x0D0C;
    /* 0x0D10 */ u8 unk_0x0D10[0xD2D - 0xD10];
    /* 0x0D2D */ u8 unk_0x0D2D;
    /* 0x0D2E */ u8 unk_0x0D2E[0xD34 - 0xD2E];
    /* 0x0D34 */ u8 unk_0x0D34;
    /* 0x0D35 */ u8 unk_0x0D35[0xD70 - 0xD35];
    /* 0x0D70 */ s32 unk_0x0D70; /* player index */
    /* 0x0D74 */ u8 unk_0x0D74[0x1244 - 0xD74];
    /* 0x1244 */ s32 unk_0x1244;
    /* 0x1248 */ u8 unk_0x1248[0x1308 - 0x1248];
    /* 0x1308 */ JPABaseEmitter* unk_0x1308;
} UnkPlayer;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* self, s32 id);
u8 fn_80231194(s32 index);
u8 fn_8025F418(UnkPlayer* player);

void fn_80277EBC(UnkPlayer* self) {
    UnkActor_80277EBC* actor;
    s32 id;

    if (self->unk_0x1308 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x1308);
        self->unk_0x1308 = NULL;
    }
    if (fn_8025F418(self)) {
        fn_80231194(self->unk_0x0D70);
    }
    self->unk_0x0494 = 0;
    self->unk_0x0498 = 0;
    self->unk_0x0CFC = 0;
    self->unk_0x0D08 = -1;
    self->unk_0x0D0C = 0;
    self->unk_0x0D34 = 0;
    self->unk_0x0499 = 0;
    self->unk_0x0BA4 = 0;

    id = self->unk_0x049C;
    if (id >= 0) {
        actor = fn_801F666C(fn_801F856C(), id);
        if (actor != NULL) {
            actor->unk_0x11C = 0;
        }
        self->unk_0x049C = -1;
    }
    if (self->unk_0x1244 != 0x34) {
        self->unk_0x0D2D = 0;
        self->unk_0x0C00 = 0;
    }
}
