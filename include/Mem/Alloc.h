#ifndef GITEN_MEM_ALLOC_H
#define GITEN_MEM_ALLOC_H

#include <rva.h>

#include <Ints.h>

void* AllocCleared(u16 count, u16 size);

void* ReallocBlock(void* block, u16 size);

void* FreeBlock(void* block);

#endif
