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

typedef struct UnkActor {
    /* 0x0000 */ u8 pad_0x0000[0xCFC];
    /* 0x0CFC */ u8 unk_0xCFC;
    /* 0x0CFD */ u8 pad_0x0CFD[0xD2D - 0xCFD];
    /* 0x0D2D */ u8 unk_0xD2D;
    /* 0x0D2E */ u8 pad_0x0D2E[0xD30 - 0xD2E];
    /* 0x0D30 */ s32 unk_0xD30;
    /* 0x0D34 */ u8 pad_0x0D34[0x1308 - 0xD34];
    /* 0x1308 */ JPABaseEmitter* unk_0x1308;
} UnkActor;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);

void fn_802708E8(UnkActor* self) {
    self->unk_0xD2D = 1;
    self->unk_0xD30 = 0;
    self->unk_0xCFC = 0;
    if (self->unk_0x1308 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x1308);
        self->unk_0x1308 = NULL;
    }
}
