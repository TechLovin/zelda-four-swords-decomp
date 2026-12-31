/* Functions from 0x8008E6A4 to 0x80093598, found by decomp-toolkit. */
#include "common.h"

/* INF1 block of a BFN font resource */
typedef struct ResFontInf1 {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 size;
    /* 0x08 */ u16 fontType;
    /* 0x0A */ u16 ascent;
    /* 0x0C */ u16 descent;
    /* 0x0E */ u16 width;
    /* 0x10 */ u16 leading;
    /* 0x12 */ u16 defaultCode;
} ResFontInf1;

/* JUTResFont */
typedef struct JUTResFont {
    /* 0x00 */ u8 unk_0x00[0x48];
    /* 0x48 */ void* mResFont;
    /* 0x4C */ ResFontInf1* mInf1Ptr;
} JUTResFont;

/* JUTResReference */
typedef struct JUTResReference {
    /* 0x00 */ u8 mType;
    /* 0x01 */ u8 mNameLength;
    /* 0x02 */ char mName[0x100];
} JUTResReference;

static inline u8 JSUHiByte(u16 value) {
    return value >> 8;
}

static inline u8 JSULoByte(u16 value) {
    return value;
}

s32 fn_80086AF8(void* stream, void* buffer, s32 length);
void* fn_800921F8(JUTResReference* self, u32 resType, void* archive);

s32 fn_80092044(JUTResFont* self, s32 chr, u16* leadPtr) {
    u8 hi = JSUHiByte(chr);
    u8 lo = JSULoByte(chr);
    s32 index = lo - 0x40;
    u16 lead;

    if (index >= 0x40) {
        index--;
    }
    lead = 0x31C;
    if (leadPtr != NULL) {
        lead = *leadPtr;
    }
    return index + (hi - 0x88) * 0xBC - 0x5E + lead;
}

void* fn_80092088(JUTResFont* self) {
    return self->mResFont;
}

s32 fn_80092090(JUTResFont* self) {
    return self->mInf1Ptr->leading;
}

void* fn_8009209C(JUTResReference* self, void* stream, u32 resType, void* archive) {
    fn_80086AF8(stream, &self->mType, 1);
    fn_80086AF8(stream, &self->mNameLength, 1);
    fn_80086AF8(stream, self->mName, self->mNameLength);
    if (self->mType == 2 || self->mType == 3 || self->mType == 4) {
        self->mName[self->mNameLength] = '\0';
    }
    return fn_800921F8(self, resType, archive);
}

void fn_80093048(void) {

}

void fn_80093338(s32 *arg0, s32 arg1) {
    *arg0 = arg1;
}

