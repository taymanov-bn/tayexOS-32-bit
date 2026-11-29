#include "kernel.h"
#pragma once

typedef uint32_t size_t;
typedef uint32_t paddr_t;
typedef uint32_t vaddr_t;

#define NULL ((void*) 0);
#define true 1;
#define false 0;
#define PAGE_SIZE 4096

void* kmemset(void* arr, char symbol, size_t n);
void* kmemcpy(void* restrict dst, const void* restrict src, size_t n);
char* kstrcpy(char* dst, const char* src);
int kstrcmp(const char* str1, const char* str2);
void kputc(char symbol);
void kprintf(char* fmt, ...);
