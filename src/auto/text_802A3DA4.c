// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkMember_802A3DA4 {
public:
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 vtable */
    virtual void unk_vt_0x08();
    virtual void unk_vt_0x0C();
    virtual void unk_vt_0x10();
    virtual void unk_vt_0x14();
    virtual void unk_vt_0x18();
    virtual void unk_vt_0x1C();
    virtual void unk_vt_0x20();
    virtual void unk_vt_0x24();
    virtual void unk_vt_0x28();
    virtual void unk_vt_0x2C();
    virtual ~UnkMember_802A3DA4(); /* 0x30 */
};

struct UnkClass_802A3DA4 {
    /* 0x00 */ const void* vtable;
    /* 0x04 */ UnkMember_802A3DA4* unk_0x4;
};

extern "C" const u8 lbl_804A7C98[];         /* vtable */
extern "C" UnkClass_802A3DA4* lbl_8053AC98; /* the instance */
extern "C" void dtor_80084580(void* ptr);   /* operator delete */

extern "C" UnkClass_802A3DA4* fn_802A3DA4(UnkClass_802A3DA4* self, s16 shouldDelete) {
    if (self != 0) {
        self->vtable = lbl_804A7C98;
        lbl_8053AC98 = 0;
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
