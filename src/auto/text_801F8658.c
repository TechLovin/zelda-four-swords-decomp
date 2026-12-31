// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_801F8658 UnkActor_801F8658;

typedef struct UnkActorVtable_801F8658 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void (*unk_0x20)(UnkActor_801F8658* self);
} UnkActorVtable_801F8658;

struct UnkActor_801F8658 {
    /* 0x000 */ UnkActorVtable_801F8658* mVtable;
    /* 0x004 */ u8 unk_0x004[0x11C - 0x4];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 unk_0x11F;
};

typedef struct UnkStruct_801F8658 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_801F8658* mActors[0x400];
} UnkStruct_801F8658;

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

u8 fn_80134CC8(UnkStruct_8053AAF8* arg0);
void fn_801A3CFC(UnkActor_801F8658* actor);
void fn_801E9AFC(void);
void fn_801E9C74(void);
