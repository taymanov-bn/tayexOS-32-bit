#include <stdint.h>
#pragma once

typedef uint32_t paddr_t;
typedef uint32_t vaddr_t;

#define PROCS_MAX 8
#define PROC_UNUSED 0
#define PROC_RUNNABLE 1

#define PANIC(fmt, ...)                                                                     \
    do {                                                                                    \
        kprintf("PANIC: %s:%d | " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__);             \
        while(1);                                                                           \
    } while(0); 

#define READ_CSR(reg) ({                                        \
    uint32_t value;                                             \
    __asm__ __volatile__ ( "csrr %0, " #reg : "=r"(value));     \
    value;                                                      \
})

#define WRITE_CSR(reg, arg)                                     \
    do {                                                        \
    uint32_t value = (arg);                                     \
    __asm__ __volatile__ ("csrw " #reg ", %0" :: "r"(value));    \
} while(0);

struct trap_frame {
    uint32_t ra;
    uint32_t gp;
    uint32_t tp;
    uint32_t a0;
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint32_t a4;
    uint32_t a5;
    uint32_t a6;
    uint32_t a7;
    uint32_t t0;
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    uint32_t t4;
    uint32_t t5;
    uint32_t t6;
    uint32_t s0;
    uint32_t s1;
    uint32_t s2;
    uint32_t s3;
    uint32_t s4;
    uint32_t s5;
    uint32_t s6;
    uint32_t s7;
    uint32_t s8;
    uint32_t s9;
    uint32_t s10;
    uint32_t s11;
    uint32_t sp;
} __attribute__((packed));


struct sbiret {
    int32_t error;
    int32_t value;
};


struct process {
    uint32_t pid;
    uint32_t state;
    vaddr_t sp;
    uint8_t stack[8192];
};


struct sbiret sbi_call(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, int32_t fid, int32_t eid);
void handler_trap(struct trap_frame* rg);
void switch_context(uint32_t* prev_sp, uint32_t* next_sp);
void boot();
void kmain();

// Таненбаум: 
// mutex  принудительно поток в сон 
// POSIX:
// mutex - отслеживает владение
