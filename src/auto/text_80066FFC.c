// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef void* ConstructorDestructor;

#define CTORCALL_COMPLETE(ctor, element) (((void (*)(void*, s16))(ctor))((element), 1))
#define DTORCALL_COMPLETE(dtor, element) (((void (*)(void*, s16))(dtor))((element), -1))

/* CodeWarrior runtime: destroys the elements built so far if __construct_array is interrupted */
class PartialArrayDestructor {
private:
    /* 0x00 */ void* mArray;
    /* 0x04 */ u32 mSize;
    /* 0x08 */ u32 mCount;
    /* 0x0C */ ConstructorDestructor mDtor;

public:
    /* 0x10 */ u32 i;

    PartialArrayDestructor(void* array, u32 size, u32 count, ConstructorDestructor dtor) {
        mArray = array;
        mSize = size;
        mCount = count;
        mDtor = dtor;
        i = count;
    }

    char* getElement(u32 index) { return (char*)mArray + mSize * index; }

    /* dtor_800670F8 */
    ~PartialArrayDestructor() {
        char* element;

        if (i < mCount && mDtor != NULL) {
            for (element = getElement(i); i > 0; i--) {
                element -= mSize;
                DTORCALL_COMPLETE(mDtor, element);
            }
        }
    }
};

extern "C" void fn_80066FFC(void* array, ConstructorDestructor ctor, ConstructorDestructor dtor, u32 size, u32 count) {
    PartialArrayDestructor destructor(array, size, count, dtor);
    char* element;

    for (destructor.i = 0, element = (char*)array; destructor.i < count; destructor.i++, element += size) {
        CTORCALL_COMPLETE(ctor, element);
    }
}
