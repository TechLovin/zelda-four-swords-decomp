// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild_802A3DA4 UnkChild_802A3DA4;

typedef struct UnkChildVtable_802A3DA4 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ void (*dtor)(UnkChild_802A3DA4* self, s32 shouldDelete);
} UnkChildVtable_802A3DA4;

struct UnkChild_802A3DA4 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ UnkChildVtable_802A3DA4* vtable;
};

typedef struct UnkClass_802A3DA4 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkChild_802A3DA4* unk_0x04;
} UnkClass_802A3DA4;

extern u8 lbl_804A7C98[];               /* vtable */
extern UnkClass_802A3DA4* lbl_8053AC98; /* instance pointer, cleared on destruction */
extern void dtor_80084580(void* ptr);   /* operator delete */
