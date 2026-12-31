// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* An object whose destructor is the first entry of its vtable. */
typedef struct OwnedObject OwnedObject;

typedef struct OwnedObjectVtbl {
    /* 0x00 */ void* unk_0x0;
    /* 0x04 */ void* unk_0x4;
    /* 0x08 */ void (*destroy)(OwnedObject* self, s16 shouldDelete);
} OwnedObjectVtbl;

struct OwnedObject {
    /* 0x00 */ OwnedObjectVtbl* vtable;
};

typedef struct Manager8042EEC8 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ OwnedObject* unk_0x4;
    /* 0x08 */ OwnedObject* unk_0x8;
    /* 0x0C */ OwnedObject* unk_0xC;
} Manager8042EEC8;

extern u8 lbl_804B1600[];             /* vtable */
extern Manager8042EEC8* lbl_8053AEC4; /* the only instance */

void dtor_80084580(void* ptr); /* operator delete */
