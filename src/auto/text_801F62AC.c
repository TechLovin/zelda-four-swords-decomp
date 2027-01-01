// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#define ROUND_UP_32(n) (((n) + 31) & ~31)

#pragma cplusplus on
typedef struct JKRHeap JKRHeap;

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
    /* 0x1C */ virtual u32 readResource(void* buffer, u32 size, const char* path);
    /* 0x20 */ virtual u32 readResource(void* buffer, u32 size, u32 type, const char* name);
    /* 0x24 */ virtual void removeResourceAll();
    /* 0x28 */ virtual bool removeResource(void* resource);
    /* 0x2C */ virtual bool detachResource(void* resource);
    /* 0x30 */ virtual s32 getResSize(const void* resource) const;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

/* The actor manager, constructed by fn_801F9078; the table is read by fn_801F620C */
struct UnkStruct_801F62AC {
    /* 0x0000 */ u8 unk_0x0000[0x3044];
    /* 0x3044 */ s32 columnCount;
    /* 0x3048 */ s32 rowCount;
    /* 0x304C */ u32* rowKeys;
    /* 0x3050 */ char** rowNames;
    /* 0x3054 */ u32* columnKeys;
    /* 0x3058 */ u32* values;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char lbl_8046A048[]; /* "EnemyParam.csv" */

void* fn_80084514(u32 size, JKRHeap* heap, s32 alignment); /* operator new[] */
}

/* Four characters as a key, like 'ABCD' */
static inline u32 makeKey(const u8* text) {
    return (text[0] << 24) | (text[1] << 16) | (text[2] << 8) | text[3];
}
#pragma cplusplus reset
