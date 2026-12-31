// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class JKRHeap;

class UnkClass_8044B80C_Member {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_8044B80C_Member();
};

/* Built by fn_8044BDCC */
struct UnkClass_8053AF30 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ UnkClass_8044B80C_Member* unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ u8 unk_0x14;
    /* 0x15 */ u8 unk_0x15;
    /* 0x16 */ u8 unk_0x16;
};

struct UnkStruct_8053AAF8_0x4 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ JKRHeap* unk_0x30;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ UnkStruct_8053AAF8_0x4* unk_0x04;
};

extern "C" {
extern JKRHeap* lbl_8053A8AC; /* JKRHeap::sCurrentHeap */
extern UnkStruct_8053AAF8* lbl_8053AAF8;

JKRHeap* fn_8008382C(JKRHeap* self); /* JKRHeap::becomeCurrentHeap */
void fn_800839B8(JKRHeap* heap);     /* JKRHeap::freeAll */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" u8 fn_8044B80C(UnkClass_8053AF30* self, u8 arg1) {
    JKRHeap* prevHeap;

    if (arg1 >= 8) {
        return 0;
    }
    if (self->unk_0x16 == 3) {
        if (self->unk_0x15 == arg1) {
            return 1;
        }
        self->unk_0x15 = arg1;
        self->unk_0x16 = 1;
        prevHeap = lbl_8053A8AC;
        fn_8008382C(lbl_8053AAF8->unk_0x04->unk_0x30);
        delete self->unk_0x8;
        self->unk_0x8 = 0;
        fn_800839B8(lbl_8053AAF8->unk_0x04->unk_0x30);
        fn_8008382C(prevHeap);
    } else if (self->unk_0x16 == 0) {
        self->unk_0x15 = arg1;
        self->unk_0x16 = 1;
    }
    return 0;
}
#pragma cplusplus reset
