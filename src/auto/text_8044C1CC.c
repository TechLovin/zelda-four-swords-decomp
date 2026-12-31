// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Child_8044C1CC Child_8044C1CC;

typedef struct ChildVtbl_8044C1CC {
    /* 0x0 */ void* unk_0x0;
    /* 0x4 */ void* unk_0x4;
    /* 0x8 */ void (*dtor)(Child_8044C1CC* self, s32 flag);
} ChildVtbl_8044C1CC;

struct Child_8044C1CC {
    /* 0x0 */ ChildVtbl_8044C1CC* vtbl;
};

typedef struct Manager_8044C1CC {
    /* 0x0 */ void* vtbl;
    /* 0x4 */ Child_8044C1CC* children[2];
} Manager_8044C1CC;

extern u8 lbl_804B1D20[];              /* vtable */
extern Manager_8044C1CC* lbl_8053AF38; /* the instance */

void dtor_80084580(void* ptr); /* operator delete */
