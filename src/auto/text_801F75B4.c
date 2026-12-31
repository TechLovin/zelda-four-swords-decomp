/* Functions from 0x801F75B4 to 0x801F7B18, found by decomp-toolkit. */
#include "common.h"

#pragma cplusplus on

typedef struct UnkActor_801F75B4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x11C - 0x8];
    /* 0x11C */ bool unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x4];
    /* 0x1A0 */ u32 unk_0x1A0;
    /* 0x1A4 */ u8 unk_0x1A4[0x4];
    /* 0x1A8 */ u8 unk_0x1A8;
} UnkActor_801F75B4;

typedef struct UnkManager_801F75B4 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_801F75B4* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkManager_801F75B4;

extern "C" s32 fn_801F7884(UnkManager_801F75B4* self, u32 type, s32 arg2) {
    UnkActor_801F75B4* actor;
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && arg2 == actor->unk_0x004 && type == actor->unk_0x1A0) {
            return self->mActors[i]->unk_0x198;
        }
    }
    return -1;
}

extern "C" s32 fn_801F7A08(UnkManager_801F75B4* self, u32 type) {
    UnkActor_801F75B4* actor;
    s32 i;

    for (i = 0; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && type == actor->unk_0x1A0) {
            return self->mActors[i]->unk_0x198;
        }
    }
    return -1;
}

extern "C" s32 fn_801F7A6C(UnkManager_801F75B4* self) {
    UnkActor_801F75B4* actor;
    s32 i;
    s32 count = 0;

    for (i = 0; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && actor->unk_0x1A8) {
            count++;
        }
    }
    return count;
}

extern "C" s32 fn_801F7AB8(UnkManager_801F75B4* self, u32 type, s32 id) {
    UnkActor_801F75B4* actor;
    s32 i;
    s32 count = 0;

    for (i = 0; i < self->mCount; i++) {
        actor = self->mActors[i];
        if (actor != NULL && actor->unk_0x11C && type == actor->unk_0x1A0 && id != actor->unk_0x198) {
            actor->unk_0x11C = false;
            count++;
        }
    }
    return count;
}

