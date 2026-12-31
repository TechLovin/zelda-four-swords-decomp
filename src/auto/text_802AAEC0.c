// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_802AAEC0 UnkActor_802AAEC0;
typedef struct JKRArchive JKRArchive;

typedef struct UnkActorVtbl_802AAEC0 {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ u8 (*unk_0x34)(UnkActor_802AAEC0* self);
} UnkActorVtbl_802AAEC0;

struct UnkActor_802AAEC0 {
    /* 0x000 */ UnkActorVtbl_802AAEC0* vtbl;
    /* 0x004 */ u8 unk_0x004[0x90 - 0x4];
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
};

/* Class and slot names follow JSystem (inferred) */
typedef struct JKRArchiveVtbl {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ void* (*getResource)(JKRArchive* self, u32 type, const char* name);
} JKRArchiveVtbl;

struct JKRArchive {
    /* 0x0 */ JKRArchiveVtbl* vtbl;
};

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

typedef struct UnkActorManager_802AAEC0 {
    /* 0x0000 */ u8 unk_0x0000[0x305C];
    /* 0x305C */ u8 unk_0x305C;
} UnkActorManager_802AAEC0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_8046C878[]; /* "bg_tenso_sch.bin" */

UnkActorManager_802AAEC0* fn_801F856C(void);
void* fn_802D6A9C(void);
void fn_802D7920(void* self, u8 value);
void fn_802FA160(void* arg0, void* sch, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
