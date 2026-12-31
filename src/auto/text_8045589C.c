// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Entry Entry;

typedef struct EntryVtbl {
    /* 0x00 */ void* rtti;
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ void* (*dtor)(Entry* self, s16 flag);
} EntryVtbl;

struct Entry {
    /* 0x00 */ EntryVtbl* vtbl;
};

typedef struct EntryManager {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ Entry* entries[11];
} EntryManager;

extern u8 lbl_804B1E1C[]; /* vtable */
extern EntryManager* lbl_8053AF50;

void dtor_80084580(void* ptr); /* operator delete */

