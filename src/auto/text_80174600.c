// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

typedef struct UnkTarget_80174600 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkTarget_80174600;

typedef struct UnkActor_80174600 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x90 - 0x004];
    /* 0x090 */ s32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x108 - 0x094];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x238 - 0x10C];
    /* 0x238 */ s32 unk_0x238; /* actor id */
} UnkActor_80174600;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern u8 lbl_804A0B90[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void fn_80138B7C(UnkStruct_8053AAF8* arg0);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
