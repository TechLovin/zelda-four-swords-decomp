// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class UnkClass_8044B3FC_Member {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_8044B3FC_Member();
};

struct UnkStruct_8044B3FC {
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkClass_8044B3FC_Member* unk_0x04;
    /* 0x08 */ UnkClass_8044B3FC_Member* unk_0x08[2];
};

extern "C" {
extern u8 lbl_804B1D00[]; /* vtable */
extern UnkStruct_8044B3FC* lbl_8053AF28; /* instance pointer, cleared on destruction */

void dtor_80084580(void* ptr); /* operator delete */
}

#pragma cplusplus reset
