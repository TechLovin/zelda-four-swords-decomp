// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkActor_802ED1F4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x11C - 0x4];
    /* 0x11C */ u8 unk_0x11C; /* active */
    /* 0x11D */ u8 unk_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 mName;
} UnkActor_802ED1F4;

typedef struct UnkManager_802ED1F4 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_802ED1F4* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkManager_802ED1F4;

extern u8 lbl_804AA2D8[]; /* vtable */
extern void* lbl_8053AAF8;
extern void* lbl_8053AF80;

void fn_80134FBC(void* self, s8 arg1);
UnkManager_802ED1F4* fn_801F856C(void); /* actor manager */
void fn_802AC09C(UnkActor_802ED1F4* self);
void fn_80458658(void* self, u8 arg1);
void* dtor_801F593C(void* self, s16 shouldDelete);
void dtor_80084580(void* ptr);

static inline s32 getCount(const UnkManager_802ED1F4* self) { return self->mCount; }
static inline UnkActor_802ED1F4* getActor(const UnkManager_802ED1F4* self, s32 index) { return self->mActors[index]; }

