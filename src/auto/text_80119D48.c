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

struct ResTIMG;

struct J2DPicture {
    J2DPicture(const ResTIMG* img); /* fn_80097800 */

    /* 0x000 */ u8 unk_0x000[0x168];
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_80119D48 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ J2DPicture* mPicture;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char* lbl_80539F10;
}

static inline const ResTIMG* getTexture(const char* name) {
    return (const ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('????', name);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80119D48(UnkStruct_80119D48* self) {
    if (self->mPicture == 0) {
        self->mPicture = new J2DPicture(
            (const ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('????', lbl_80539F10));
    }
}
#pragma cplusplus reset
