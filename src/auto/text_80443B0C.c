// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on
#pragma use_lmw_stmw on

// Message info block of a BMG file ("INF1"), right after the 0x20-byte file header.
struct BmgInfoEntry {
    /* 0x0 */ u32 offset;
    /* 0x4 */ u16 messageId;
    /* 0x6 */ u16 unk_0x6;
};

struct BmgInfoBlock {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 size;
    /* 0x08 */ u16 entryCount;
    /* 0x0A */ u16 entrySize;
    /* 0x0C */ u8 unk_0x0C[0x4];
    /* 0x10 */ BmgInfoEntry entries[1];
};

/* Class and method names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

class JUTFont {
public:
    /* 0x08 */ virtual ~JUTFont();
    /* 0x0C */ virtual void setGX();
    /* 0x10 */ virtual void setGX(const void* color1, const void* color2);
    /* 0x14 */ virtual f32 drawChar_scale(f32 x, f32 y, f32 width, f32 height, int chr, bool flag);
    /* 0x18 */ virtual int getLeading() const;
    /* 0x1C */ virtual int getAscent() const;
    /* 0x20 */ virtual int getDescent() const;
    /* 0x24 */ virtual int getHeight() const;
    /* 0x28 */ virtual int getWidth() const;
    /* 0x2C */ virtual void getWidthEntry(int chr, struct JUTFontWidth* width) const;
    /* 0x30 */ virtual int getCellWidth() const;
    /* 0x34 */ virtual int getCellHeight() const;
    /* 0x38 */ virtual int getFontType() const;
    /* 0x3C */ virtual void* getResFont() const;
    /* 0x40 */ virtual bool isLeadByte(int chr) const;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA8];
    /* 0xA8 */ JKRArchive* unk_0xA8;
};

struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x154];
    /* 0x154 */ JUTFont* mFont;
};

extern "C" {
extern const char lbl_8048FBD0[]; /* "gc_four_swords_text_e.bmg" */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AD78* lbl_8053AD78;
}

/* Copies a message to buffer, with its number tags (group 3, tags 3 and 4) replaced by value */
extern "C" void fn_80443B0C(void* self, char* buffer, s32 index, s32 value) {
    BmgInfoBlock* info = (BmgInfoBlock*)((u8*)lbl_8053AAF8->unk_0xA8->getResource('????', lbl_8048FBD0) + 0x20);
    char* data = (char*)info + info->size; // "DAT1" block
    char* text = data + info->entries[index].offset + 8;
    s32 pos = 0;
    s32 length = 0;

    while (text[pos] != '\0') {
        if (text[pos] == 0x1A) {
            if (text[pos + 2] == 3 &&
                ((text[pos + 3] == 0 && text[pos + 4] == 3) || (text[pos + 3] == 0 && text[pos + 4] == 4))) {
                s32 rest = value;
                s32 digit;

                if (value >= 10000) {
                    digit = rest / 10000;
                    rest %= 10000;
                    buffer[length++] = digit + '0';
                }
                if (value >= 1000) {
                    digit = rest / 1000;
                    rest %= 1000;
                    buffer[length++] = digit + '0';
                }
                if (value >= 100) {
                    digit = rest / 100;
                    rest %= 100;
                    buffer[length++] = digit + '0';
                }
                if (value >= 10) {
                    digit = rest / 10;
                    rest %= 10;
                    buffer[length++] = digit + '0';
                }
                buffer[length++] = rest + '0';
            }
            pos += text[pos + 1];
        } else {
            buffer[length] = text[pos];
            s32 chr = text[pos];
            pos++;
            length++;
            if (lbl_8053AD78->mFont->isLeadByte((u8)chr)) {
                buffer[length++] = text[pos++];
            }
        }
    }
    buffer[length] = text[pos];
}

#pragma use_lmw_stmw reset
#pragma exceptions reset
#pragma cplusplus reset
