// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class OwnedObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~OwnedObject();
};

class UnkClass_8037B0B8 {
public:
    /* 0x0 */ void** mVtable;
    /* 0x4 */ OwnedObject* unk_0x4;
    /* 0x8 */ OwnedObject* unk_0x8;
    /* 0xC */ u8 unk_0xC;
}; // size 0x10

extern "C" {
extern void* lbl_804AE9B0[];            /* UnkClass_8037B0B8 vtable */
extern UnkClass_8037B0B8* lbl_8053AD70; /* the current instance */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset
