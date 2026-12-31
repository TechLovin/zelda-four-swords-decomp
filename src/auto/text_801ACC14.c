// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801ACC14 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x104]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x128];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x28];
    /* 0x260 */ s32 unk_0x260; /* actor id, or -1 */
    /* 0x264 */ u8 unk_0x264[0x38];
    /* 0x29C */ void* unk_0x29C[2];
} UnkActor_801ACC14;

extern u8 lbl_804A3334[]; /* vtable */
extern s32 lbl_8053ABE0;

void fn_801EE434(void* arg0);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self);
