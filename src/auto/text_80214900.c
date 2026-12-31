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
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor;

typedef struct UnkStruct_80214900 {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ JPABaseEmitter* unk_0x18;
    /* 0x1C */ u8 unk_0x1C[0x30 - 0x1C];
    /* 0x30 */ s32 unk_0x30; /* actor id, -1 if none */
    /* 0x34 */ void* unk_0x34;
} UnkStruct_80214900;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);
void fn_801CDC8C(void* self, u32 soundId);

void fn_80214900(UnkStruct_80214900* self) {
    s32 id = self->unk_0x30;

    if (id >= 0) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), id);
        if (actor != NULL) {
            actor->unk_0x11C = 0;
        }
        self->unk_0x30 = -1;
    }
    if (self->unk_0x18 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x18);
        self->unk_0x18 = NULL;
    }
    fn_801CDC8C(self->unk_0x34, 0x4000E);
}
