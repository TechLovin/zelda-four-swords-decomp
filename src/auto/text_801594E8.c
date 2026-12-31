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

class JKRHeap;
class JUTPalette;
class JUTTexture;
struct ResTIMG;

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char lbl_80465E28[]; /* "circle.bti" */
extern void* lbl_804A0160[];      /* vtable */

void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);              /* operator new */
void fn_800923D8(JUTTexture* self, const ResTIMG* img, u8 tlutName); /* JUTTexture::storeTIMG */
}

class JUTTexture {
public:
    JUTTexture(const ResTIMG* img) {
        mEmbPalette = 0;
        fn_800923D8(this, img, 0);
        mFlags &= 2;
    }

    void* operator new(u32 size, JKRHeap* heap, s32 alignment) { return fn_8008440C(size, heap, alignment); }

    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ JUTPalette* mEmbPalette;
    /* 0x2C */ u8 unk_0x2C[0x3B - 0x2C];
    /* 0x3B */ u8 mFlags;
    /* 0x3C */ u8 unk_0x3C[0x4];
}; // size 0x40

// Owns a JUTTexture (destructor: fn_80159484).
struct UnkObject_80159484 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ JUTTexture* mTexture;
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkObject_80159484* fn_801594E8(UnkObject_80159484* self, JKRHeap* heap) {
    self->vtable = lbl_804A0160;
    self->unk_0x4 = -1;
    self->mTexture = new (heap, 0) JUTTexture((const ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('????', lbl_80465E28));
    return self;
}
#pragma cplusplus reset
