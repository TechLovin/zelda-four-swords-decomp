// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on
#pragma use_lmw_stmw on

struct ResFONT;
class J2DTextBox;
class JUTResFont;
class UnkStruct_80391A1C;

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

/* Class and method names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA8];
    /* 0xA8 */ JKRArchive* unk_0xA8;
};

extern "C" {
extern const u8 lbl_804AF070[];   /* vtable */
extern const char lbl_804755B0[]; /* "rock_24_20_4i_e.bfn" */
extern const char lbl_804755C4[]; /* "gc_four_swords_text_e.bmg" */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_805430C8;

void fn_8003B2CC(void);                                                      /* empty Vec3 constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
JUTResFont* fn_80090DF0(JUTResFont* self, const ResFONT* resFont, void* heap);
J2DTextBox* fn_8009E018(J2DTextBox* self, const char* fontName, const char* string, s16 length);
UnkStruct_80391A1C* fn_80391A1C(UnkStruct_80391A1C* self, s32 arg1);
}

class JKRHeap;

class JUTResFont {
public:
    JUTResFont(const ResFONT* resFont, JKRHeap* heap); /* fn_80090DF0 */

    /* 0x00 */ u8 unk_0x00[0x70];
}; // size 0x70

class J2DTextBox {
public:
    J2DTextBox(const char* fontName, const char* string, s16 length) { fn_8009E018(this, fontName, string, length); }

    /* 0x000 */ u8 unk_0x000[0x138];
}; // size 0x138

class UnkStruct_80391A1C {
public:
    UnkStruct_80391A1C(s32 index) { fn_80391A1C(this, index); }

    /* 0x00 */ u8 unk_0x00[0x5C];
}; // size 0x5C

struct UnkStruct_8053AD78 {
    /* 0x000 */ const void* vtable;
    /* 0x004 */ J2DTextBox* mTextBox;
    /* 0x008 */ void* mMessageData; // bmg file
    /* 0x00C */ Vec3 unk_0x0C[4];
    /* 0x03C */ s32 unk_0x3C;
    /* 0x040 */ s32 unk_0x40;
    /* 0x044 */ s32 unk_0x44;
    /* 0x048 */ s32 unk_0x48;
    /* 0x04C */ s32 unk_0x4C[4];
    /* 0x05C */ f32 unk_0x5C;
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ s32 unk_0x7C;
    /* 0x080 */ char mText[100];
    /* 0x0E4 */ u8 unk_0xE4;
    /* 0x0E5 */ u8 unk_0xE5;
    /* 0x0E6 */ u8 unk_0xE6;
    /* 0x0E7 */ u8 unk_0xE7;
    /* 0x0E8 */ u8 unk_0xE8;
    /* 0x0E9 */ u8 unk_0xE9;
    /* 0x0EA */ u8 unk_0xEA;
    /* 0x0EB */ u8 unk_0xEB;
    /* 0x0EC */ u8 unk_0xEC;
    /* 0x0ED */ u8 unk_0xED;
    /* 0x0EE */ u8 unk_0xEE;
    /* 0x0EF */ u8 unk_0xEF[0x10C - 0xEF];
    /* 0x10C */ s32 unk_0x10C;
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ UnkStruct_80391A1C* unk_0x114[4];
    /* 0x124 */ Vec3 unk_0x124[4];
    /* 0x154 */ JUTResFont* mFont;
};

extern "C" UnkStruct_8053AD78* lbl_8053AD78; /* the instance */

static inline JUTResFont* createFont(const void* resFont) {
    return new JUTResFont((const ResFONT*)resFont, 0);
}

extern "C" UnkStruct_8053AD78* fn_8038DA00(UnkStruct_8053AD78* self) {
    void* resource;

    self->vtable = lbl_804AF070;
    fn_80066FFC(self->unk_0x0C, (void*)fn_8003B2CC, 0, sizeof(Vec3), 4);
    fn_80066FFC(self->unk_0x124, (void*)fn_8003B2CC, 0, sizeof(Vec3), 4);
    lbl_8053AD78 = self;

    resource = lbl_8053AAF8->unk_0xA8->getResource('????', lbl_804755B0);
    self->mFont = new JUTResFont((const ResFONT*)resource, 0);
    resource = lbl_8053AAF8->unk_0xA8->getResource('????', lbl_804755C4);
    self->mMessageData = resource;

    for (int i = 0; i < 4; i++) {
        self->unk_0x114[i] = new UnkStruct_80391A1C(i);
        self->unk_0x0C[i].x = lbl_805430C8;
        self->unk_0x0C[i].y = lbl_805430C8;
        self->unk_0x0C[i].z = lbl_805430C8;
        self->unk_0x4C[i] = 0;
    }

    self->unk_0xEC = 0;
    self->mText[0] = '\0';
    self->unk_0x3C = self->unk_0x40 = -1;
    self->unk_0x7C = 0;
    self->unk_0xE5 = 0;
    self->unk_0x6C = self->unk_0x70 = self->unk_0x74 = self->unk_0x78 = lbl_805430C8;
    self->unk_0xE4 = 0;
    self->unk_0x5C = self->unk_0x60 = self->unk_0x64 = self->unk_0x68 = lbl_805430C8;
    self->unk_0xE6 = 0;
    self->unk_0xE7 = 0;
    self->unk_0xE8 = 0;
    self->unk_0x44 = 0;
    self->unk_0xE9 = 0;
    self->unk_0x48 = 0;
    self->unk_0xEA = 0;
    self->unk_0xEB = 0;
    self->unk_0x10C = 0;
    self->unk_0xED = 0;
    self->unk_0x110 = 0;
    self->unk_0xEE = 0;
    self->mTextBox = new J2DTextBox(lbl_804755B0, self->mText, sizeof(self->mText));
    return self;
}

#pragma use_lmw_stmw reset
#pragma exceptions reset
#pragma cplusplus reset
