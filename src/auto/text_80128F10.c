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

struct UnkStruct_80128F10 {
    /* 0x000 */ u8 unk_0x000[0x23C];
    /* 0x23C */ void* unk_0x23C; /* texture lbl_80539F38 ("kk_black.bti") */
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char* lbl_80539F38;

void fn_8010DF98(UnkStruct_80128F10* self);
void fn_80128728(UnkStruct_80128F10* self, u32 state);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80128F10(UnkStruct_80128F10* self) {
    fn_8010DF98(self);
    self->unk_0x23C = lbl_8053AAF8->unk_0xA4->getResource('????', lbl_80539F38);
    fn_802D7440(fn_802D6A9C(), 0);
    fn_80128728(self, 0);
}
#pragma cplusplus reset
