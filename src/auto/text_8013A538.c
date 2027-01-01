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

#pragma cplusplus on
extern "C" UnkClass_8013A27C* fn_8013A538(UnkClass_8013A27C* self, JKRHeap* heap) {
    self->mVtable = lbl_8049F080;
    lbl_8053AB00 = heap;

    fn_80083A68(heap);
    UnkClass_8013A538_Member* member = (UnkClass_8013A538_Member*)fn_8008440C(0x13290, heap, 0);
    if (member != NULL) {
        member = fn_802DE64C(member);
    }
    self->unk_0x0C = member;
    fn_80083A68(heap);

    member = (UnkClass_8013A538_Member*)fn_8008440C(0x74, heap, 0);
    if (member != NULL) {
        member = fn_8023F8B0(member);
    }
    self->unk_0x04 = member;
    fn_80083A68(heap);

    member = (UnkClass_8013A538_Member*)fn_8008440C(0x3060, heap, 0);
    if (member != NULL) {
        member = fn_801F9078(member, heap);
    }
    self->unk_0x08 = member;
    fn_80083A68(heap);

    member = (UnkClass_8013A538_Member*)fn_8008440C(0x28, heap, 0);
    if (member != NULL) {
        member = fn_802A3E2C(member);
    }
    self->unk_0x10 = member;
    fn_80083A68(heap);
    fn_80083A68(heap);

    member = (UnkClass_8013A538_Member*)fn_8008440C(0x2C0, heap, 0);
    if (member != NULL) {
        member = fn_8043F504(member);
    }
    self->unk_0x14 = member;
    fn_80083A68(heap);

    member = (UnkClass_8013A538_Member*)fn_8008440C(0x60, heap, 0);
    if (member != NULL) {
        member = fn_80439C78(member);
    }
    self->unk_0x18 = member;
    fn_80083A68(heap);

    member = (UnkClass_8013A538_Member*)fn_8008440C(0x10, heap, 0);
    if (member != NULL) {
        member = fn_8037B0B8(member);
    }
    self->unk_0x1C = member;
    fn_80083A68(heap);

    UnkStruct_80191744* member20 = (UnkStruct_80191744*)fn_8008440C(0x7F0, heap, 0);
    if (member20 != NULL) {
        member20 = fn_801917E0(member20, heap);
    }
    self->unk_0x20 = member20;
    fn_80083A68(heap);

    UnkStruct_8016EE84* member24 = (UnkStruct_8016EE84*)fn_8008440C(0x1F8, heap, 0);
    if (member24 != NULL) {
        member24 = fn_8016F0BC(member24, heap);
    }
    self->unk_0x24 = member24;

    if ((lbl_80529DEC.unk_0x118 == 9 && lbl_80529DEC.unk_0x11C == 3) ||
        (lbl_80529DEC.unk_0x118 == 8 && lbl_80529DEC.unk_0x11C == 2)) {
        self->mHeap = fn_800814D4(550000, heap, false);
        if (self->mHeap == NULL) {
            if (lbl_8053AB08 == 0) {
                lbl_8053AB04 = 0;
                lbl_8053AB08 = 1;
            }
            if (lbl_8053AB04 == 0) {
                lbl_8053AB04 = 1;
                OSReport(lbl_80465920, 600000 / 1024.0f, fn_80083A3C(heap) / 1024.0f,
                         fn_80083A68(heap) / 1024.0f);
            }
        } else {
            OSReport(lbl_80465960);
        }
        fn_8008382C(heap);

        UnkClass_8013A538_Member* member2C = (UnkClass_8013A538_Member*)fn_8008440C(0x18, heap, 0);
        if (member2C != NULL) {
            member2C = fn_8044BDCC(member2C);
        }
        self->unk_0x2C = member2C;
    } else {
        self->mHeap = 0;
        self->unk_0x2C = 0;
    }
    return self;
}
#pragma cplusplus reset
