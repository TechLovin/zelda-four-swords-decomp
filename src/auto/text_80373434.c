// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkVec3_80373434 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkStruct_80373434 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ UnkVec3_80373434 mPos;
    /* 0x018 */ u8 unk_0x018[0x23C - 0x18];
    /* 0x23C */ s32 unk_0x23C; /* index in lbl_804AE560 */
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char* lbl_804AE560[5]; /* texture names */

void fn_802F745C(void* arg0, UnkVec3_80373434* pos, void* timg, void* arg3); /* draws a texture at pos */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80373434(UnkStruct_80373434* self) {
    void* timg = lbl_8053AAF8->unk_0xA4->getResource('TIMG', lbl_804AE560[self->unk_0x23C]);

    if (self->unk_0x004 < 8) {
        fn_802F745C(lbl_8053AB10->unk_0x20, &self->mPos, timg, NULL);
    }
}
#pragma cplusplus reset
