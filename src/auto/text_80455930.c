// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct ResTIMG;

struct J2DPicture {
    J2DPicture(const ResTIMG* img); /* fn_80097800 */

    /* 0x000 */ u8 unk_0x000[0x168];
};

struct UnkEntry_80455A74 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ s32 unk_0x0C; /* set to -1 by the constructor */
    /* 0x10 */ u8 unk_0x10;
    /* 0x11 */ u8 unk_0x11;
    /* 0x12 */ u8 unk_0x12[2];
}; // size 0x14

// Owns 11 pictures (destructor: fn_8045589C).
struct UnkClass_8045589C {
    void clearEntries() {
        for (s32 i = 0; i < 128; i++) {
            mEntries[i].unk_0x11 = 0;
        }
    }

    /* 0x000 */ void* vtable;
    /* 0x004 */ J2DPicture* mPictures[11];
    /* 0x030 */ UnkEntry_80455A74 mEntries[128];
}; // size 0xA30

extern "C" {
extern void* lbl_804B1E1C[];       /* vtable */
extern const char* lbl_804B1DF0[]; /* texture names, one per picture */
extern UnkClass_8045589C* lbl_8053AF50;

void fn_80455A74(UnkEntry_80455A74* self);                                   /* entry constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_804030C4(u32 type, const char* name);                               /* gets a resource from the archive */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkClass_8045589C* fn_80455930(UnkClass_8045589C* self) {
    s32 i;
    ResTIMG* img;

    self->vtable = lbl_804B1E1C;
    fn_80066FFC(self->mEntries, (void*)fn_80455A74, NULL, sizeof(UnkEntry_80455A74), 128);

    for (i = 0; i < 11; i++) {
        img = (ResTIMG*)fn_804030C4('TIMG', lbl_804B1DF0[i]);
        self->mPictures[i] = new J2DPicture(img);
    }

    for (i = 0; i < 128; i++) {
        self->mEntries[i].unk_0x11 = 0;
    }

    lbl_8053AF50 = self;
    return self;
}
#pragma cplusplus reset
