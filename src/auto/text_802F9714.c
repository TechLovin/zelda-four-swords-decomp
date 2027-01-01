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

struct UnkStruct_802F9714 {
    /* 0x00 */ u8 unk_0x00[0x88];
    /* 0x88 */ u8* unk_0x88[(0xF8 - 0x88) / 4]; /* real count unknown */
    /* 0xF8 */ u8* mExpandBuffer;               /* 0x8000 bytes */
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

/* Two 4-bit pixels, in the other order */
static inline u8* getBuffer(UnkStruct_802F9714* self, s32 index, s32 offset) {
    return self->unk_0x88[index] + offset;
}

static inline u8 swapPixels(u32 pixels) {
    return ((pixels >> 4) & 0xF) | ((pixels & 0xF) << 4);
}

static inline void copyPixels(u8* dst, const u8* src, u32 size) {
    for (u32 i = 0; i < size; i++) {
        dst[i] = swapPixels(src[i]);
    }
    DCFlushRange(dst, size);
}

static inline void copyPixels(s8* dst, const u8* src, u32 size) {
    for (u32 i = 0; i < size; i++) {
        dst[i] = swapPixels(src[i]);
    }
    DCFlushRange(dst, size);
}

static inline u8* getBuffer(UnkStruct_802F9714* self, s32 index) {
    return self->unk_0x88[index];
}

/* Two 4-bit pixels */
struct UnkPixelPair {
    u8 high : 4;
    u8 low : 4;
};

static inline u8* expandData(UnkStruct_802F9714* self, u8* src) {
    if (fn_8007E5F0(src) != 0) {
        fn_8007E2DC(src, self->mExpandBuffer, 0x8000, 0);
        return self->mExpandBuffer;
    }
    return src;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802F9714(UnkStruct_802F9714* self, u8* src, s32 offset, s32 index, s32 dstOffset, u32 size) {
    u8* dst;
    s32 end;

    if (size == 0) {
        s32 dataSize = getDataSize(src);
        if (dataSize < 0) {
            end = 0x8000;
        } else {
            end = dataSize;
        }
    } else {
        end = size;
    }

    dst = self->unk_0x88[index];
    dst = dst + dstOffset;
    copyPixels(dst, expandData(self, src) + offset, end);
}
#pragma cplusplus reset
