// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkMember_802ACB68 {
public:
    virtual ~UnkMember_802ACB68();
};

struct UnkClass_802ACB68 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ UnkMember_802ACB68* unk_0x4;
};

extern "C" void* lbl_804A8390[];            /* vtable */
extern "C" void dtor_80084580(void* ptr); /* operator delete */
