// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class JKRHeap;
class JKRArchive;
class JUTFont;
class J2DScreen;

/* Class, slot and parameter names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

class J2DTextBox : public J2DPane {
public:
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void setFont(JUTFont* font);
};

class J2DScreen {
public:
    J2DScreen(); /* fn_8009C4EC */

    J2DPane* search(u64 tag) { return ((J2DPane*)this)->search(tag); }

    /* 0x000 */ u8 unk_0x000[0x118];
}; // size 0x118

class UnkCommandBase_80401E10 {
public:
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ u8 mIsDone;
    /* 0x08 */ virtual ~UnkCommandBase_80401E10();
};

/* mounts an archive in the background */
class UnkCommand_80401E10 : public UnkCommandBase_80401E10 {
public:
    /* 0x0C */ u8 mMountDirection;
    /* 0x10 */ s32 mEntryNum;
    /* 0x14 */ JKRArchive* mArchive;
    /* 0x18 */ JKRHeap* mHeap;
    virtual ~UnkCommand_80401E10();
}; // size 0x1C

/* Staff roll pages, built by fn_8044BDCC */
struct UnkClass_8053AF30 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ J2DScreen* mScreen;
    /* 0x0C */ UnkCommand_80401E10* mCommand;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ u8 unk_0x14;
    /* 0x15 */ u8 mPage;
    /* 0x16 */ u8 mState;
};

struct UnkStruct_8053AAF8_0x4 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ JKRHeap* unk_0x30;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ UnkStruct_8053AAF8_0x4* unk_0x04;
};

struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x154];
    /* 0x154 */ JUTFont* mFont;
};

extern "C" {
extern JKRHeap* lbl_8053A8AC; /* JKRHeap::sCurrentHeap */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AD78* lbl_8053AD78;

int fn_8006B414(char* str, u32 size, const char* format, ...);                       /* snprintf */
JKRHeap* fn_8008382C(JKRHeap* self);                                                 /* JKRHeap::becomeCurrentHeap */
bool fn_8009C69C(J2DScreen* self, const char* name, u32 flags, JKRArchive* archive); /* J2DScreen::setPriority */
char* fn_8009F0D0(J2DTextBox* self);                                                 /* J2DTextBox::getStringPtr */
f32 fn_803832BC(char* text, u32 messageId, s32 number, char* text2, char* text3);
UnkCommand_80401E10* fn_80401E10(const char* path, u8 mountDirection, JKRHeap* heap);
}

/* message of each page */
const u32 lbl_80490F48[8] = { 0x85B, 0x85C, 0x85D, 0x85E, 0x85F, 0x860, 0x862, 0x863 };
const char lbl_80490F68[] = "/GC4Sword_usa/staff/staff%d.arc";
const char lbl_80490F88[] = "staffroll_p%d.blo";
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8044B960(UnkClass_8053AF30* self) {
    if (self->mState == 1 || self->mState == 2) {
        JKRHeap* prevHeap = lbl_8053A8AC;
        fn_8008382C(lbl_8053AAF8->unk_0x04->unk_0x30);

        if (self->mState == 1) {
            char path[31];
            fn_8006B414(path, sizeof(path), lbl_80490F68, self->mPage + 1);
            self->mCommand = fn_80401E10(path, 0, lbl_8053AAF8->unk_0x04->unk_0x30);
            self->mState = 2;
        }

        if (self->mCommand != NULL && self->mCommand->mIsDone == 1) {
            self->mScreen = new J2DScreen();

            char name[17];
            fn_8006B414(name, sizeof(name), lbl_80490F88, self->mPage + 1);
            fn_8009C69C(self->mScreen, name, 0x1100000, self->mCommand->mArchive);

            JUTFont* font1 = lbl_8053AD78->mFont;
            ((J2DTextBox*)self->mScreen->search('Tstf01'))->setFont(font1);
            JUTFont* font2 = lbl_8053AD78->mFont;
            ((J2DTextBox*)self->mScreen->search('Tstf02'))->setFont(font2);

            fn_803832BC(fn_8009F0D0((J2DTextBox*)self->mScreen->search('Tstf01')), lbl_80490F48[self->mPage], 0, 0, 0);
            fn_803832BC(fn_8009F0D0((J2DTextBox*)self->mScreen->search('Tstf02')), lbl_80490F48[self->mPage], 0, 0, 0);

            if (self->mPage == 5) {
                JUTFont* font3 = lbl_8053AD78->mFont;
                ((J2DTextBox*)self->mScreen->search('Tstf03'))->setFont(font3);
                JUTFont* font4 = lbl_8053AD78->mFont;
                ((J2DTextBox*)self->mScreen->search('Tstf04'))->setFont(font4);

                fn_803832BC(fn_8009F0D0((J2DTextBox*)self->mScreen->search('Tstf03')), 0x861, 0, 0, 0);
                fn_803832BC(fn_8009F0D0((J2DTextBox*)self->mScreen->search('Tstf04')), 0x861, 0, 0, 0);
            }

            delete self->mCommand;
            self->mState = 3;
        }
        fn_8008382C(prevHeap);
    }
}
#pragma cplusplus reset
