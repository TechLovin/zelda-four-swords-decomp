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

static inline char* getEnemyParam() {
    return (char*)lbl_8053AAF8->unk_0xA4->getResource('ENM ', lbl_8046A048);
}

static inline s32 getEnemyParamSize() {
    return lbl_8053AAF8->unk_0xA4->getResSize(getEnemyParam());
}

/* Four characters as a key, like 'ABCD' */
static inline u32 makeKey(const u8* text) {
    return (text[0] << 24) | (text[1] << 16) | (text[2] << 8) | text[3];
}

/* One row per enemy (key, name, values), the first row has the column keys */
static inline void parseEnemyParam(UnkStruct_801F62AC* self, JKRHeap* heap, char* text, s32 size) {
    self->columnCount = 0;
    for (s32 i = 0;; i++) {
        if (text[i] == ',') {
            self->columnCount++;
        } else if (text[i] == '\n') {
            break;
        }
    }
    self->columnCount--;

    self->rowCount = 0;
    for (s32 i = 0; i <= size; i++) {
        if (text[i] == '\n') {
            self->rowCount++;
        }
    }
    self->rowCount--;

    self->rowKeys = (u32*)fn_80084514(ROUND_UP_32(self->rowCount) * sizeof(u32), heap, 0);
    self->rowNames = (char**)fn_80084514(ROUND_UP_32(self->rowCount) * sizeof(char*), heap, 0);
    self->columnKeys = (u32*)fn_80084514(ROUND_UP_32(self->columnCount) * sizeof(u32), heap, 0);
    self->values = (u32*)fn_80084514(ROUND_UP_32(self->rowCount * self->columnCount) * sizeof(u32), heap, 0);

    for (s32 i = 0, column = 0, start = 0;; i++) {
        char c = text[i];
        if (c == ',' || c == '\n') {
            if (column > 1) {
                self->columnKeys[column - 2] = makeKey((u8*)&text[start]);
            }
            if (c == ',') {
                column++;
                start = i + 1;
            } else {
                break;
            }
        }
    }

    for (s32 i = 0, column = 0, start = 0, row = 0; i <= size; i++) {
        char c = text[i];
        if (c == ',' || c == '\n' || c == '\0') {
            if (row > 0 && (c != '\0' || column >= 2)) {
                if (column == 0) {
                    self->rowKeys[row - 1] = makeKey((u8*)&text[start]);
                } else if (column == 1) {
                    self->rowNames[row - 1] = &text[start];
                    text[i] = '\0';
                } else {
                    s32 value = 0;
                    for (s32 j = start; j < i; j++) {
                        char digit = text[j];
                        if (digit >= '0' && digit <= '9') {
                            value = value * 10 + (digit - '0');
                        }
                    }
                    self->values[column + (row - 1) * self->columnCount - 2] = value;
                }
            }
            if (c == ',' || c == '\0') {
                column++;
                start = i + 1;
            } else if (c == '\n') {
                start = i + 1;
                column = 0;
                row++;
            }
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801F62AC(UnkStruct_801F62AC* actorMgr, JKRHeap* heap) {
    char* text = getEnemyParam();
    s32 size = getEnemyParamSize();
    UnkStruct_801F62AC* self = (UnkStruct_801F62AC*)lbl_8053AAF8;

    self->columnCount = 0;
    for (s32 i = 0;; i++) {
        if (text[i] == ',') {
            self->columnCount++;
        } else if (text[i] == '\n') {
            break;
        }
    }
    self->columnCount--;

    self->rowCount = 0;
    for (s32 i = 0; i <= size; i++) {
        if (text[i] == '\n') {
            self->rowCount++;
        }
    }
    self->rowCount--;

    self->rowKeys = (u32*)fn_80084514(ROUND_UP_32(self->rowCount) * sizeof(u32), heap, 0);
    self->rowNames = (char**)fn_80084514(ROUND_UP_32(self->rowCount) * sizeof(char*), heap, 0);
    self->columnKeys = (u32*)fn_80084514(ROUND_UP_32(self->columnCount) * sizeof(u32), heap, 0);
    self->values = (u32*)fn_80084514(ROUND_UP_32(self->rowCount * self->columnCount) * sizeof(u32), heap, 0);

    for (s32 i = 0, column = 0, start = 0;; i++) {
        char c = text[i];
        if (c == ',' || c == '\n') {
            if (column > 1) {
                self->columnKeys[column - 2] = makeKey((u8*)&text[start]);
            }
            if (c == ',') {
                column++;
                start = i + 1;
            } else {
                break;
            }
        }
    }

    for (s32 i = 0, column = 0, start = 0, row = 0; i <= size; i++) {
        char c = text[i];
        if (c == ',' || c == '\n' || c == '\0') {
            if (row > 0 && (c != '\0' || column >= 2)) {
                if (column == 0) {
                    self->rowKeys[row - 1] = makeKey((u8*)&text[start]);
                } else if (column == 1) {
                    self->rowNames[row - 1] = &text[start];
                    text[i] = '\0';
                } else {
                    s32 value = 0;
                    for (s32 j = start; j < i; j++) {
                        char digit = text[j];
                        if (digit >= '0' && digit <= '9') {
                            value = value * 10 + (digit - '0');
                        }
                    }
                    self->values[column + (row - 1) * self->columnCount - 2] = value;
                }
            }
            if (c == ',' || c == '\0') {
                column++;
                start = i + 1;
            } else if (c == '\n') {
                start = i + 1;
                column = 0;
                row++;
            }
        }
    }
}
#pragma cplusplus reset
