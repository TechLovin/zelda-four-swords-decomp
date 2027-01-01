// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

struct JUTColor : public GXColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }
    void set(u32 color) { *(u32*)&r = color; }
};

struct GXRenderModeObj {
    /* 0x00 */ u32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
};

struct JUTVideo {
    int getFbWidth() const { return mRenderObj->fbWidth; }
    int getEfbHeight() const { return mRenderObj->efbHeight; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
};

class JUTFont {
public:
    /* 0x08 */ virtual ~JUTFont();
    /* 0x0C */ virtual void setGX();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual int getLeading() const;
    /* 0x1C */ virtual int getAscent() const;
    /* 0x20 */ virtual int getDescent() const;
    /* 0x24 */ virtual int getHeight() const;
};

class J2DPicture {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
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
    /* 0x3C */ virtual void unkVirtual_0x3C();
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
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void unkVirtual_0xB8();
    /* 0xBC */ virtual void unkVirtual_0xBC();
    /* 0xC0 */ virtual void unkVirtual_0xC0();
    /* 0xC4 */ virtual void unkVirtual_0xC4();
    /* 0xC8 */ virtual void unkVirtual_0xC8();
    /* 0xCC */ virtual void unkVirtual_0xCC();
    /* 0xD0 */ virtual void unkVirtual_0xD0();
    /* 0xD4 */ virtual void unkVirtual_0xD4();
    /* 0xD8 */ virtual void unkVirtual_0xD8();
    /* 0xDC */ virtual void unkVirtual_0xDC();
    /* 0xE0 */ virtual void unkVirtual_0xE0();
    /* 0xE4 */ virtual void unkVirtual_0xE4();
    /* 0xE8 */ virtual void unkVirtual_0xE8();
    /* 0xEC */ virtual void unkVirtual_0xEC();
    /* 0xF0 */ virtual void unkVirtual_0xF0();
    /* 0xF4 */ virtual void unkVirtual_0xF4();
    /* 0xF8 */ virtual void unkVirtual_0xF8();
    /* 0xFC */ virtual void unkVirtual_0xFC();
    /* 0x100 */ virtual void unkVirtual_0x100();
    /* 0x104 */ virtual void unkVirtual_0x104();
    /* 0x108 */ virtual void unkVirtual_0x108();
    /* 0x10C */ virtual void unkVirtual_0x10C();
    /* 0x110 */ virtual void unkVirtual_0x110();
    /* 0x114 */ virtual void unkVirtual_0x114();
    /* 0x118 */ virtual void unkVirtual_0x118();
    /* 0x11C */ virtual void unkVirtual_0x11C();
    /* 0x120 */ virtual void unkVirtual_0x120();
    /* 0x124 */ virtual void unkVirtual_0x124();
    /* 0x128 */ virtual void unkVirtual_0x128();
    /* 0x12C */ virtual void unkVirtual_0x12C();
    /* 0x130 */ virtual bool setBlackWhite(JUTColor black, JUTColor white);

    /* 0x004 */ u8 unk_0x004[0x164];
}; // size 0x168

class JKRHeap;
class J3DDrawBuffer;
struct J2DOrthoGraph;
struct J2DPrint;
struct JUTTexture;
struct ResTIMG;
struct UnkClass_8030E718;
struct UnkObject_8013F378;
struct UnkObject_80159484;
struct UnkStruct_80160278;
struct UnkStruct_802FFDEC;

struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x154];
    /* 0x154 */ JUTFont* mFont;
};

/* destructor: fn_8013BE60 */
struct UnkStruct_8053AB10 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ JKRHeap* mHeap;
    /* 0x08 */ J3DDrawBuffer* unk_0x08;
    /* 0x0C */ J3DDrawBuffer* unk_0x0C;
    /* 0x10 */ J2DOrthoGraph* unk_0x10;
    /* 0x14 */ J2DOrthoGraph* unk_0x14;
    /* 0x18 */ J2DPrint* mPrint;
    /* 0x1C */ J2DPicture* mBlackPicture;
    /* 0x20 */ UnkStruct_802FFDEC* unk_0x20;
    /* 0x24 */ UnkClass_8030E718* unk_0x24;
    /* 0x28 */ UnkObject_8013F378* unk_0x28;
    /* 0x2C */ UnkObject_80159484* unk_0x2C;
    /* 0x30 */ UnkStruct_80160278* unk_0x30;
    /* 0x34 */ JUTTexture* mTexture;
}; // size 0x38

extern "C" {
extern void* lbl_8049F108[];      /* UnkStruct_8053AB10 vtable */
extern const char lbl_80465970[]; /* "kk_black.bti" */
extern JUTVideo* lbl_8053A980;    /* JUTVideo::sManager */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053AD78* lbl_8053AD78;

JKRHeap* fn_8008382C(JKRHeap* self);                             /* JKRHeap::becomeCurrentHeap */
s32 fn_80083A68(JKRHeap* heap);                                  /* JKRHeap::getTotalFreeSize */
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);       /* operator new */
JKRHeap* fn_80084BAC(u32 size, JKRHeap* parent, bool errorFlag); /* JKRSolidHeap::create */
s32 fn_80084D84(JKRHeap* self);                                  /* JKRSolidHeap::adjustSize */
void fn_800C1DB8(J3DDrawBuffer* self);                           /* J3DDrawBuffer::initialize */
int fn_800C1E20(J3DDrawBuffer* self, u32 size);                  /* J3DDrawBuffer::allocBuffer */
void* fn_804030C4(u32 type, const char* name);                   /* gets a resource from the archive */

/* constructors */
JUTTexture* fn_80092270(JUTTexture* self, s32 width, s32 height, s32 format);
J2DOrthoGraph* fn_800937B0(J2DOrthoGraph* self, f32 x, f32 y, f32 width, f32 height, f32 far, f32 near);
J2DPicture* fn_80097800(J2DPicture* self, const ResTIMG* img);
J2DPrint* fn_8009AAFC(J2DPrint* self, JUTFont* font, f32 charSpacing, f32 lineSpacing);
UnkObject_8013F378* fn_8013F3E4(UnkObject_8013F378* self, JKRHeap* parent);
UnkObject_80159484* fn_801594E8(UnkObject_80159484* self, JKRHeap* heap);
UnkStruct_80160278* fn_801602E8(UnkStruct_80160278* self, JKRHeap* heap);
UnkStruct_802FFDEC* fn_802FFDEC(UnkStruct_802FFDEC* self, JKRHeap* heap);
UnkClass_8030E718* fn_8030E718(UnkClass_8030E718* self);
}

class J3DDrawBuffer {
public:
    J3DDrawBuffer(u32 size) {
        fn_800C1DB8(this);
        fn_800C1E20(this, size);
    }

    void* operator new(u32 size, JKRHeap* heap, s32 alignment) { return fn_8008440C(size, heap, alignment); }

    /* 0x00 */ u8 unk_0x00[0x24];
}; // size 0x24
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053AB10* fn_8013BFEC(UnkStruct_8053AB10* self, JKRHeap* heap) {
    J2DPrint* print;
    JUTFont* font;

    self->vtable = lbl_8049F108;
    fn_80083A68(heap);
    lbl_8053AB10 = self;

    self->mHeap = fn_80084BAC(-1, heap, false);
    fn_8008382C(self->mHeap);
    self->unk_0x08 = new (self->mHeap, 0) J3DDrawBuffer(0x80);
    self->unk_0x0C = new (self->mHeap, 0) J3DDrawBuffer(0x80);
    fn_80084D84(self->mHeap);
    fn_8008382C(heap);

    J2DOrthoGraph* graph = (J2DOrthoGraph*)fn_8008440C(0xD4, heap, 0);
    if (graph != NULL) {
        graph = fn_800937B0(graph, 0.0f, 0.0f, lbl_8053A980->getFbWidth(), lbl_8053A980->getEfbHeight(), -10000.0f,
                            10000.0f);
    }
    self->unk_0x10 = graph;

    graph = (J2DOrthoGraph*)fn_8008440C(0xD4, heap, 0);
    if (graph != NULL) {
        graph = fn_800937B0(graph, 0.0f, 0.0f, lbl_8053A980->getFbWidth(), lbl_8053A980->getEfbHeight(), -10000.0f,
                            10000.0f);
    }
    self->unk_0x14 = graph;

    font = lbl_8053AD78->mFont;
    print = (J2DPrint*)fn_8008440C(0x5C, heap, 0);
    if (print != NULL) {
        print = fn_8009AAFC(print, font, 0.0f, font->getHeight());
    }
    self->mPrint = print;

    JUTTexture* texture = (JUTTexture*)fn_8008440C(0x40, heap, 0);
    if (texture != NULL) {
        texture = fn_80092270(texture, lbl_8053A980->getFbWidth(), lbl_8053A980->getEfbHeight(), 4);
    }
    self->mTexture = texture;

    UnkStruct_802FFDEC* member20 = (UnkStruct_802FFDEC*)fn_8008440C(0xE464, heap, 0);
    if (member20 != NULL) {
        member20 = fn_802FFDEC(member20, heap);
    }
    self->unk_0x20 = member20;

    UnkClass_8030E718* member24 = (UnkClass_8030E718*)fn_8008440C(0x85C, heap, 0);
    if (member24 != NULL) {
        member24 = fn_8030E718(member24);
    }
    self->unk_0x24 = member24;

    UnkObject_8013F378* member28 = (UnkObject_8013F378*)fn_8008440C(0x411C, heap, 0);
    if (member28 != NULL) {
        member28 = fn_8013F3E4(member28, heap);
    }
    self->unk_0x28 = member28;

    UnkObject_80159484* member2C = (UnkObject_80159484*)fn_8008440C(0x10, heap, 0);
    if (member2C != NULL) {
        member2C = fn_801594E8(member2C, heap);
    }
    self->unk_0x2C = member2C;

    UnkStruct_80160278* member30 = (UnkStruct_80160278*)fn_8008440C(0x298, heap, 0);
    if (member30 != NULL) {
        member30 = fn_801602E8(member30, heap);
    }
    self->unk_0x30 = member30;

    const ResTIMG* img = (const ResTIMG*)fn_804030C4('TIMG', lbl_80465970);
    J2DPicture* picture = (J2DPicture*)fn_8008440C(sizeof(J2DPicture), heap, 0);
    if (picture != NULL) {
        picture = fn_80097800(picture, img);
    }
    self->mBlackPicture = picture;
    self->mBlackPicture->setBlackWhite(JUTColor(0x000000FF), JUTColor(0));
    return self;
}
#pragma cplusplus reset
