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

struct UnkStruct_802F9BE8 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ u16* unk_0x24;
    /* 0x28 */ u16* unk_0x28[8];
    /* 0x48 */ u8 unk_0x48[0xF8 - 0x48];
    /* 0xF8 */ u8* mExpandBuffer; /* 0x8000 bytes */
};

extern "C" {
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

static inline u8* expandData(UnkStruct_802F9BE8* self, u8* src) {
    if (fn_8007E5F0(src) != 0) {
        fn_8007E2DC(src, self->mExpandBuffer, 0x8000, 0);
        return self->mExpandBuffer;
    }
    return src;
}

static inline u16* getBuffer(UnkStruct_802F9BE8* self, s32 index, u32 offset) {
    if (index >= 0 && index < 4) {
        return &self->unk_0x28[index][offset / 2];
    } else if (index >= 4 && index < 8) {
        return &self->unk_0x28[index][offset / 2];
    } else {
        return &self->unk_0x28[index][offset / 2];
    }
}

static inline u16 makeU16(u8 low, u8 high) {
    return (high << 8) | low;
}

static inline u16 readU16LE(const u8* data) {
    return (data[1] << 8) | data[0];
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802F99DC(UnkStruct_802F9BE8* self, u8* src, s32 offset, s32 index, u32 dstOffset, u32 size) {
    u16* dst;
    u8* data;
    u32 end;

    if (size == 0) {
        s32 dataSize = getDataSize(src);
        if (dataSize < 0) {
            end = 0x2000;
        } else {
            end = dataSize;
        }
    } else {
        end = size;
    }

    data = expandData(self, src);
    data += offset;
    if (index >= 0 && index < 4) {
        dst = self->unk_0x28[index];
        dst += dstOffset / 2;
    } else if (index >= 4 && index < 8) {
        dst = self->unk_0x28[index];
        dst += dstOffset / 2;
    } else {
        dst = self->unk_0x28[index];
        dst += dstOffset / 2;
    }

    for (u32 i = 0; i < end; i += 2) {
        dst[i / 2] = makeU16(data[i], data[i + 1]);
    }
}
#pragma cplusplus reset
