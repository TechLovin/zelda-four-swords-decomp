// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
    /* 0x1C */ virtual u32 readResource(void* dst, u32 dstLength, const char* path);
    /* 0x20 */ virtual u32 readResource(void* dst, u32 dstLength, u32 type, const char* name);
    /* 0x24 */ virtual void removeResourceAll();
    /* 0x28 */ virtual bool removeResource(void* resource);
    /* 0x2C */ virtual bool detachResource(void* resource);
    /* 0x30 */ virtual s32 getResSize(const void* resource) const;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

/* same object as in text_802F93F4.c */
struct UnkStruct_802F9DA8 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ u8* mPalettes[3];       /* RGB5A3 */
    /* 0x018 */ u8* mTintedPalettes[3]; /* real count unknown */
    /* 0x024 */ u8 unk_0x024[0xF8 - 0x24];
    /* 0x0F8 */ u8* mExpandBuffer; /* 0x8000 bytes */
    /* 0x0FC */ u8 unk_0x0FC[0x114 - 0xFC];
    /* 0x114 */ u16 mFirstColors[3]; /* first color of each of mPalettes, before it is made transparent */
};

extern "C" {
void DCFlushRange(void* addr, u32 nBytes);
void fn_8007E2DC(u8* src, u8* dst, u32 srcLength, u32 dstLength); /* JKRDecomp::decode */
s32 fn_8007E5F0(u8* src);                                         /* JKRDecomp::checkCompressed */

extern UnkStruct_8053AAF8* lbl_8053AAF8;
}

/* Size of the data once expanded, from the header of a SZP / SZS file */
inline u32 JKRDecompExpandSize(const u8* src) {
    return (src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7];
}

/* Expanded size of a resource, negative if the archive doesn't know it */
static inline s32 getDataSize(u8* src) {
    if (fn_8007E5F0(src) != 0) {
        return JKRDecompExpandSize(src);
    }
    return lbl_8053AAF8->unk_0xA4->getResSize(src);
}

static inline u8* expandData(UnkStruct_802F9DA8* self, u8* src) {
    if (fn_8007E5F0(src) != 0) {
        fn_8007E2DC(src, self->mExpandBuffer, 0x8000, 0);
        return self->mExpandBuffer;
    }
    return src;
}

static inline u16 readColor(const u8* src) {
    return (src[0] << 8) | src[1];
}

static inline void writeColor(u8* dst, u16 color) {
    dst[0] = color >> 8;
    dst[1] = color;
}

/* Little-endian BGR555 to opaque RGB5A3 */
static inline u16 convertColor(const u8* src) {
    u16 color = src[0] | (src[1] << 8);

    return ((color & 0x1F) << 10) | (color & 0x3E0) | ((color >> 10) & 0x1F) | 0x8000;
}

/* The first color of each palette of 16 is transparent; returns the very first one */
static inline u16 convertPalettes(const u8* src, u8* dst, u32 size) {
    u16 color;
    u16 firstColor;

    for (s32 i = 0; i < size; i += 2) {
        if (i != 0 && (i & 0x1F) == 0) {
            color = 0;
        } else {
            color = convertColor(&src[i]);
            if (i == 0) {
                firstColor = color;
                color = 0;
            }
        }
        writeColor(&dst[i], color);
    }
    return firstColor;
}

/* The first color of each palette of 16 is transparent; returns the original very first color */
static inline u16 convertPalettes(const u8* src, s32 offset, u8* dst, u32 size) {
    u16 firstColor;

    for (s32 i = 0; i < size; i += 2) {
        u16 color;

        if (i != 0 && (i & 0x1F) == 0) {
            color = 0;
        } else {
            color = convertColor(&src[offset + i]);
            if (i == 0) {
                firstColor = color;
                color = 0;
            }
        }
        writeColor(&dst[i], color);
    }
    return firstColor;
}

/* Opaque RGB5A3 to the 4-bit form with alpha 4 of 7 */
static inline u16 makeTranslucent(u16 color) {
    return ((color >> 3) & 0xF00) | 0x4000 | ((color >> 2) & 0xF0) | ((color >> 1) & 0xF);
}

static inline s32 tintComponent(s32 value, f32 scale, f32 offset) {
    s32 result = value * scale + offset;

    if (result < 0) {
        result = 0;
    } else if (result > 31) {
        result = 31;
    }
    return result;
}

static inline u16 makeColor(u8 r, u8 g, u8 b) {
    return (r << 10) | 0x8000 | (g << 5) | b;
}

/* rotate: the new red, green and blue are the old blue, red and green */
static inline u16 tintColor(u16 color, f32 scale, f32 offset, u8 rotate) {
    if (color & 0x8000) {
        u8 r = tintComponent((color >> 10) & 0x1F, scale, offset);
        u8 g = tintComponent((color >> 5) & 0x1F, scale, offset);
        u8 b = tintComponent(color & 0x1F, scale, offset);

        if (rotate) {
            color = makeColor(b, r, g);
        } else {
            color = makeColor(r, g, b);
        }
    }
    return color;
}

static inline void tintPalettes(const u8* src, u8* dst, u32 size, u8 rotate) {
    for (s32 i = 0; i < size; i += 2) {
        u16 color = (src[i] << 8) | src[i + 1];

        writeColor(&dst[i], tintColor(color, 1.0f, 0.0f, rotate));
    }
    DCFlushRange(dst, size);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802F9DA8(UnkStruct_802F9DA8* self, u8* src, s32 offset, s32 index, s32 dstOffset, u32 size, u8 rotate) {
    s32 end;
    s32 color;
    u16 firstColor;

    if (size == 0) {
        s32 dataSize = getDataSize(src);
        if (dataSize < 0) {
            end = 0x200;
        } else {
            end = dataSize;
        }
    } else {
        end = size;
    }

    const u8* data = expandData(self, src) + offset;
    u8* dst = self->mPalettes[index] + dstOffset;

    /* the first color of each palette of 16 is transparent */
    for (s32 i = 0; i < (u32)end; i += 2) {
        u16 newColor;

        if (i != 0 && (i & 0x1F) == 0) {
            newColor = 0;
        } else {
            newColor = convertColor(&data[i]);
            if (i == 0) {
                firstColor = newColor;
                newColor = 0;
            }
        }
        writeColor(&dst[i], newColor);
    }
    self->mFirstColors[index] = firstColor;

    /* colors 8 to 10 of palette 13 */
    u8* palettes = self->mPalettes[index];
    color = makeTranslucent(readColor(&palettes[0x1B0]));
    palettes[0x1B0] = color >> 8;
    palettes[0x1B1] = color;
    palettes = self->mPalettes[index];
    color = makeTranslucent(readColor(&palettes[0x1B2]));
    palettes[0x1B2] = color >> 8;
    palettes[0x1B3] = color;
    palettes = self->mPalettes[index];
    color = makeTranslucent(readColor(&palettes[0x1B4]));
    palettes[0x1B4] = color >> 8;
    palettes[0x1B5] = color;

    tintPalettes(self->mPalettes[index] + dstOffset, self->mTintedPalettes[index] + dstOffset, end, rotate);
}
#pragma cplusplus reset
