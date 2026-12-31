// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkActor_80319A58 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ f32 pos[3];
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 params;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x238 - 0x1A4];
    /* 0x238 */ u32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x258 - 0x23C];
    /* 0x258 */ s32 unk_0x258; /* id of the linked actor */
} UnkActor_80319A58;

typedef struct UnkActorManager_80319A58 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_80319A58* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager_80319A58;

UnkActorManager_80319A58* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 arg2, f32* pos, s32 params, s32 arg5, s32 arg6);

static inline s32 getCount(const UnkActorManager_80319A58* self) {
    return self->mCount;
}

static inline UnkActor_80319A58* getActor(const UnkActorManager_80319A58* self, s32 index) {
    return self->mActors[index];
}

void fn_80319A58(UnkActor_80319A58* self) {
    u32 params;
    s32 id;
    s32 count;
    s32 i;

    if (self->unk_0x238 != 0) {
        return;
    }
    count = getCount(fn_801F856C());
    for (i = 0; i < count; i++) {
        UnkActor_80319A58* actor = getActor(fn_801F856C(), i);
        if (actor != NULL && actor->mType == 'JIJI' && actor->unk_0x004 == self->unk_0x004) {
            params = actor->params;
            if (((params >> 16) & 0xFF) == 0x2A) {
                self->unk_0x258 = fn_801F9484(fn_801F856C(), 'SNPC', self->unk_0x004, actor->pos,
                                              (params & 0xFFF) | 0x90000, -1, -1);
                id = self->unk_0x258;
                if (id >= 0) {
                    UnkActor_80319A58* npc = fn_801F666C(fn_801F856C(), id);
                    npc->unk_0x258 = self->mId;
                    actor->unk_0x11C = 0;
                }
                return;
            }
        }
    }
}
