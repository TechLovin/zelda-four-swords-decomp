// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class JKRHeap;
class UnkClass_8013A538_Member;
struct UnkStruct_8016EE84;
struct UnkStruct_80191744;

/* destroyed by fn_8013A27C */
class UnkClass_8013A27C {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ UnkClass_8013A538_Member* unk_0x04;
    /* 0x08 */ UnkClass_8013A538_Member* unk_0x08;
    /* 0x0C */ UnkClass_8013A538_Member* unk_0x0C;
    /* 0x10 */ UnkClass_8013A538_Member* unk_0x10;
    /* 0x14 */ UnkClass_8013A538_Member* unk_0x14;
    /* 0x18 */ UnkClass_8013A538_Member* unk_0x18;
    /* 0x1C */ UnkClass_8013A538_Member* unk_0x1C;
    /* 0x20 */ UnkStruct_80191744* unk_0x20;
    /* 0x24 */ UnkStruct_8016EE84* unk_0x24;
    /* 0x28 */ u8 unk_0x28[4];
    /* 0x2C */ UnkClass_8013A538_Member* unk_0x2C;
    /* 0x30 */ JKRHeap* mHeap;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
};

extern "C" {
extern void* lbl_8049F080[]; /* UnkClass_8013A27C vtable */
extern UnkStruct_80529DEC lbl_80529DEC;
extern JKRHeap* lbl_8053AB00;
extern s32 lbl_8053AB04;          /* the heap failure was reported */
extern s8 lbl_8053AB08;           /* lbl_8053AB04 is initialized */
extern const char lbl_80465920[]; /* Exp heap of %fK failed, largest free block %fK, total free %fK */
extern const char lbl_80465960[]; /* heap allocation succeeded */

void OSReport(const char* msg, ...);
JKRHeap* fn_800814D4(u32 size, JKRHeap* parent, bool errorFlag); /* JKRExpHeap::create */
JKRHeap* fn_8008382C(JKRHeap* self);                             /* JKRHeap::becomeCurrentHeap */
s32 fn_80083A3C(JKRHeap* heap);                                  /* JKRHeap::getFreeSize */
s32 fn_80083A68(JKRHeap* heap);                                  /* JKRHeap::getTotalFreeSize */
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);       /* operator new */

/* constructors */
UnkStruct_8016EE84* fn_8016F0BC(UnkStruct_8016EE84* self, JKRHeap* heap);
UnkStruct_80191744* fn_801917E0(UnkStruct_80191744* self, JKRHeap* heap);
UnkClass_8013A538_Member* fn_801F9078(UnkClass_8013A538_Member* self, JKRHeap* heap);
UnkClass_8013A538_Member* fn_8023F8B0(UnkClass_8013A538_Member* self);
UnkClass_8013A538_Member* fn_802A3E2C(UnkClass_8013A538_Member* self);
UnkClass_8013A538_Member* fn_802DE64C(UnkClass_8013A538_Member* self);
UnkClass_8013A538_Member* fn_8037B0B8(UnkClass_8013A538_Member* self);
UnkClass_8013A538_Member* fn_80439C78(UnkClass_8013A538_Member* self);
UnkClass_8013A538_Member* fn_8043F504(UnkClass_8013A538_Member* self);
UnkClass_8013A538_Member* fn_8044BDCC(UnkClass_8013A538_Member* self);
}
#pragma cplusplus reset
