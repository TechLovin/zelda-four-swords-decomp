// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Any class whose first virtual function is its destructor */
class UnkObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkObject();
};

class UnkStruct_8043711C {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkObject* unk_0x04;
    /* 0x08 */ UnkObject* unk_0x08;
    /* 0x0C */ UnkObject* unk_0x0C;
    /* 0x10 */ UnkObject* unk_0x10;
    /* 0x14 */ UnkObject* unk_0x14;
    /* 0x18 */ UnkObject* unk_0x18;
    /* 0x1C */ UnkObject* unk_0x1C[6];
    /* 0x34 */ UnkObject* unk_0x34;
};

extern "C" {
extern u8 lbl_804B16A8[]; /* UnkStruct_8043711C vtable */

void dtor_80084580(void* ptr); /* operator delete */
}
