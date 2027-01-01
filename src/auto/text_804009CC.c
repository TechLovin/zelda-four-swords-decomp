// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on
class UnkClass_8053ACA8;
class UnkClass_804429B4;
struct UnkCommand_80401E10;
struct JUTVideo;

typedef void (*ResetCallback)(s32 port, void* arg);

struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
    /* 0x08 */ u16 xfbHeight;
    /* 0x0A */ u16 viXOrigin;
    /* 0x0C */ u16 viYOrigin;
    /* 0x0E */ u16 viWidth;
    /* 0x10 */ u16 viHeight;
    /* 0x14 */ s32 xFBmode;
    /* 0x18 */ u8 field_rendering;
    /* 0x19 */ u8 aa;
    /* 0x1A */ u8 sample_pattern[12][2];
    /* 0x32 */ u8 vfilter[7];
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ void* unk_0x008; /* heap */
    /* 0x00C */ u8 unk_0x00C[0x223 - 0xC];
    /* 0x223 */ u8 unk_0x223;
    /* 0x224 */ u8 unk_0x224;
    /* 0x225 */ u8 unk_0x225;
    /* 0x226 */ u8 unk_0x226[0x354 - 0x226];
}; // size 0x354

extern "C" {
u32 OSGetResetCode(void);
void fn_80044D28(u32 on); /* OSSetProgressiveMode */
u32 fn_8004D388(void);    /* VIGetDTVStatus */
void fn_80092FD0(JUTVideo* self, const GXRenderModeObj* mode); /* JUTVideo::setRenderMode */
char* fn_8009AE50(u32 size);
void fn_80139994(s32 port, void* arg);
void fn_802B1DE8(UnkClass_8053ACA8* self);
void fn_802B1EB0(UnkClass_8053ACA8* self);
UnkClass_8053ACA8* fn_802B1EFC(UnkClass_8053ACA8* self);
UnkCommand_80401E10* fn_80401E10(const char* path, u8 mountDirection, void* heap);
UnkClass_804429B4* fn_804429B4(UnkClass_804429B4* self);
}

class UnkClass_8053ACA8 {
public:
    UnkClass_8053ACA8() { fn_802B1EFC(this); }

    /* 0x0 */ void* mVtable;
    /* 0x4 */ u8 unk_0x4;
    /* 0x5 */ u8 unk_0x5;
    /* 0x6 */ u8 unk_0x6;
    /* 0x7 */ u8 unk_0x7;
}; // size 0x8

class UnkClass_804429B4 {
public:
    UnkClass_804429B4() { fn_804429B4(this); }

    /* 0x0 */ void* mVtable;
    /* 0x4 */ u8 unk_0x4;
}; // size 0x8

class UnkClass_804009CC {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ UnkClass_8053ACA8* unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ UnkClass_804429B4* unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ s32 unk_0x2C;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ u8 unk_0x34[0x44 - 0x34];
    /* 0x44 */ UnkCommand_80401E10* unk_0x44;
    /* 0x48 */ u8 unk_0x48[0x60 - 0x48];
    /* 0x60 */ u8 unk_0x60;
    /* 0x64 */ f32 unk_0x64;
    /* 0x68 */ f32 unk_0x68;
    /* 0x6C */ u8 unk_0x6C[0x6E - 0x6C];
    /* 0x6E */ s16 unk_0x6E;
    /* 0x70 */ s16 unk_0x70;
    /* 0x72 */ s16 unk_0x72;
    /* 0x74 */ s16 unk_0x74;
    /* 0x76 */ u8 unk_0x76;
    /* 0x77 */ u8 unk_0x77;
    /* 0x78 */ u8 unk_0x78;
    /* 0x79 */ u8 unk_0x79;
    /* 0x7A */ u8 unk_0x7A;
};

extern "C" {
extern void* lbl_804B0F50[]; /* UnkClass_804009CC vtable */
extern UnkStruct_80529DEC lbl_80529DEC;
extern const GXRenderModeObj lbl_8048C17C;
extern const char lbl_80479C34[]; /* "/GC4Sword_usa/agb/client_thread.arc" */
extern const f32 lbl_805437D8;    /* 0.0f */
extern ResetCallback lbl_8053A93C; /* C3ButtonReset::sCallback */
extern void* lbl_8053A940;         /* C3ButtonReset::sCallbackArg */
extern u8 lbl_8053A951;            /* C3ButtonReset::sResetOccurred */
extern JUTVideo* lbl_8053A980;     /* JUTVideo::sManager */
extern UnkClass_804009CC* lbl_8053AAF0;
extern UnkClass_8053ACA8* lbl_8053ACA8;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkClass_804009CC* fn_804009CC(UnkClass_804009CC* self) {
    self->mVtable = lbl_804B0F50;
    lbl_8053AAF0 = self;

    if (lbl_80529DEC.unk_0x223 == 1) {
        self->unk_0x7A = 1;
        lbl_80529DEC.unk_0x223 = 0;
    } else {
        self->unk_0x7A = 0;
    }
    if (lbl_80529DEC.unk_0x224 == 1) {
        if (lbl_80529DEC.unk_0x225 != 1) {
            self->unk_0x7A = 1;
        }
        lbl_80529DEC.unk_0x224 = 0;
    }

    fn_8009AE50(0x400);
    if (OSGetResetCode() == 0 || self->unk_0x7A) {
        if (fn_8004D388() == 0) {
            fn_80044D28(0);
            fn_80092FD0(lbl_8053A980, &lbl_8048C17C);
        } else {
            fn_80092FD0(lbl_8053A980, &lbl_8048C17C);
        }
    }

    self->unk_0x60 = 0;
    self->unk_0x6E = 0;
    self->unk_0x64 = lbl_805437D8;
    self->unk_0x76 = 0;
    self->unk_0x70 = 0;
    self->unk_0x72 = 0;
    self->unk_0x68 = lbl_805437D8;
    self->unk_0x74 = 0x30;
    self->unk_0x79 = 0;
    self->unk_0x78 = 0;
    self->unk_0x04 = 0;
    self->unk_0x08 = 0;
    self->unk_0x10 = 0;
    self->unk_0x0C = new UnkClass_8053ACA8();
    self->unk_0x14 = new UnkClass_804429B4();
    self->unk_0x18 = 0;
    self->unk_0x1C = 0;
    self->unk_0x20 = 0;
    self->unk_0x24 = 0;
    self->unk_0x28 = 0;
    self->unk_0x2C = 0;
    self->unk_0x30 = 0;
    fn_802B1EB0(self->unk_0x0C);
    self->unk_0x44 = fn_80401E10(lbl_80479C34, 0, lbl_80529DEC.unk_0x008);
    fn_802B1DE8(lbl_8053ACA8);

    lbl_8053A951 = FALSE;
    lbl_8053A93C = fn_80139994;
    lbl_8053A940 = 0;
    return self;
}
#pragma cplusplus reset
