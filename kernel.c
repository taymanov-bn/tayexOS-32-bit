#include "kernel.h"
#include "common.h"

typedef uint32_t size_t;


extern char __bss[], __bss_end[], __stack_top[], __free_ram[], __free_ram_end[];
struct process procs[PROCS_MAX];

struct sbiret sbi_call(int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, int32_t fid, int32_t eid) {

    register int32_t a0 __asm__("a0") = arg0;
    register int32_t a1 __asm__("a1") = arg1;
    register int32_t a2 __asm__("a2") = arg2;
    register int32_t a3 __asm__("a3") = arg3;
    register int32_t a4 __asm__("a4") = arg4;
    register int32_t a5 __asm__("a5") = arg5;
    register int32_t a6 __asm__("a6") = fid;
    register int32_t a7 __asm__("a7") = eid;

    __asm__ __volatile__("ecall"
        : "=r"(a0), "=r"(a1) // изменение только регистров a0 a1
        : "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4), "r"(a5), "r"(a6), "r"(a7)
        : "memory");

    return (struct sbiret) {.error = a0, .value = a1};
}

void handler_trap(struct trap_frame* rg) {
    uint32_t scause = READ_CSR(scause); // Указывает тип исключения. Ядро считывает его для определения этого типа.
    uint32_t stval = READ_CSR(stval); // Доп инфа об исключении
    uint32_t error_addr = READ_CSR(sepc);
    PANIC("trap scause: %x stval: %x sepc: %x", scause, stval, error_addr);
}

paddr_t allocate_pages(uint32_t n) {
    static paddr_t curr_page = (paddr_t) __free_ram;
    paddr_t page = curr_page;
    curr_page += n * PAGE_SIZE;

    if (curr_page > (paddr_t)__free_ram_end) PANIC("Out of memory");

    kmemset((void*)page, 0, n * PAGE_SIZE);
    return page;
}

struct process* create_proc(uint32_t pc) {
    struct process* proc = NULL;
    uint32_t i = 0;
    for (i = 0; i < PROCS_MAX; i++) {
        if (procs[i].state == PROC_UNUSED) {
            proc = &procs[i];
            break;
        } 
    }

    if (!proc) PANIC("procs are full");

    uint32_t* sp = (uint32_t *) &proc->stack[sizeof(proc->stack)]; // stack[8192] уже попадаем в чужую память
    *--sp = 0;
    *--sp = 0;
    *--sp = 0;
    *--sp = 0;
    *--sp = 0;
    *--sp = 0;
    *--sp = 0;
    *--sp = 0;
    *--sp = 0;
    *--sp = 0;
    *--sp = 0;
    *--sp = 0;
    *--sp = pc;

    proc->pid = i+1;
    proc->state = PROC_RUNNABLE;
    proc->sp = (uint32_t)sp;
    return proc;
}


__attribute__((naked));
__attribute__((aligned(4)));
void kernel_entry() {
    __asm__ __volatile__ (
        "csrrw sp, sscratch, sp\n"
        "addi sp, sp, -4 * 31\n"
        "sw ra, 4 * 0(sp)\n"
        "sw gp, 4 * 1(sp)\n"
        "sw tp, 4 * 2(sp)\n"
        "sw a0, 4 * 3(sp)\n"
        "sw a1, 4 * 4(sp)\n"
        "sw a2, 4 * 5(sp)\n"
        "sw a3, 4 * 6(sp)\n"
        "sw a4, 4 * 7(sp)\n"
        "sw a5, 4 * 8(sp)\n"
        "sw a6, 4 * 9(sp)\n"
        "sw a7, 4 * 10(sp)\n"
        "sw t0, 4 * 11(sp)\n"
        "sw t1, 4 * 12(sp)\n"
        "sw t2, 4 * 13(sp)\n"
        "sw t3, 4 * 14(sp)\n"
        "sw t4, 4 * 15(sp)\n"
        "sw t5, 4 * 16(sp)\n"
        "sw t6, 4 * 17(sp)\n"
        "sw s0, 4 * 18(sp)\n"
        "sw s1, 4 * 19(sp)\n"
        "sw s2, 4 * 20(sp)\n"
        "sw s3, 4 * 21(sp)\n"
        "sw s4, 4 * 22(sp)\n"
        "sw s5, 4 * 23(sp)\n"
        "sw s6, 4 * 24(sp)\n"
        "sw s7, 4 * 25(sp)\n"
        "sw s8, 4 * 26(sp)\n"
        "sw s9, 4 * 27(sp)\n"
        "sw s10, 4 * 28(sp)\n"
        "sw s11, 4 * 29(sp)\n"
        
        "csrr a0, sscratch\n"
        "sw a0, 4 * 30(sp)\n"

        "addi a0, sp, 4*31\n"
        "csrw sscratch, a0\n"

        "mv a0, sp\n"

        "call handler_trap\n"

        "lw ra, 4 * 0(sp)\n"
        "lw gp, 4 * 1(sp)\n"
        "lw tp, 4 * 2(sp)\n"
        "lw a0, 4 * 3(sp)\n"
        "lw a1, 4 * 4(sp)\n"
        "lw a2, 4 * 5(sp)\n"
        "lw a3, 4 * 6(sp)\n"
        "lw a4, 4 * 7(sp)\n"
        "lw a5, 4 * 8(sp)\n"
        "lw a6, 4 * 9(sp)\n"
        "lw a7, 4 * 10(sp)\n"
        "lw t0, 4 * 11(sp)\n"
        "lw t1, 4 * 12(sp)\n"
        "lw t2, 4 * 13(sp)\n"
        "lw t3, 4 * 14(sp)\n"
        "lw t4, 4 * 15(sp)\n"
        "lw t5, 4 * 16(sp)\n"
        "lw t6, 4 * 17(sp)\n"
        "lw s0, 4 * 18(sp)\n"
        "lw s1, 4 * 19(sp)\n"
        "lw s2, 4 * 20(sp)\n"
        "lw s3, 4 * 21(sp)\n"
        "lw s4, 4 * 22(sp)\n"
        "lw s5, 4 * 23(sp)\n"
        "lw s6, 4 * 24(sp)\n"
        "lw s7, 4 * 25(sp)\n"
        "lw s8, 4 * 26(sp)\n"
        "lw s9, 4 * 27(sp)\n"
        "lw s10, 4 * 28(sp)\n"
        "lw s11, 4 * 29(sp)\n"
        "lw sp, 4 * 30(sp)\n"
        "sret\n"
    );
}

__attribute__((naked))
void switch_context(uint32_t* prev_sp, uint32_t* next_sp) {
    __asm__ __volatile__ (
        "addi sp, sp, -4 * 13\n"
        "sw ra, 4* 0(sp)\n"
        "sw s0, 4* 1(sp)\n"
        "sw s1, 4* 2(sp)\n"
        "sw s2, 4* 3(sp)\n"
        "sw s3, 4* 4(sp)\n"
        "sw s4, 4* 5(sp)\n"
        "sw s5, 4* 6(sp)\n"
        "sw s6, 4* 7(sp)\n"
        "sw s7, 4* 8(sp)\n"
        "sw s8, 4* 9(sp)\n"
        "sw s9, 4* 10(sp)\n"
        "sw s10, 4* 11(sp)\n"
        "sw s11, 4* 12(sp)\n"

        "sw sp, (a0)\n"
        "lw sp, (a1)\n"

        "lw ra, 4* 0(sp)\n"
        "lw s0, 4* 1(sp)\n"
        "lw s1, 4* 2(sp)\n"
        "lw s2, 4* 3(sp)\n"
        "lw s3, 4* 4(sp)\n"
        "lw s4, 4* 5(sp)\n"
        "lw s5, 4* 6(sp)\n"
        "lw s6, 4* 7(sp)\n"
        "lw s7, 4* 8(sp)\n"
        "lw s8, 4* 9(sp)\n"
        "lw s9, 4* 10(sp)\n"
        "lw s10, 4* 11(sp)\n"
        "lw s11, 4* 12(sp)\n"
        "addi sp, sp, 4 * 13\n"
        "ret\n"
    );
}



__attribute__((section(".text.boot")))
__attribute__((naked))
void boot() {
    __asm__ __volatile__ (
        "mv sp, %[stack_top]\n"
        "j kmain\n"
        :
        : [stack_top] "r" (__stack_top)
    );
}

struct process* current_proc;
struct process* idle_proc;

void yield() {
    struct process* next = idle_proc;

    for (uint32_t i = 0; i < PROCS_MAX; i++) {
        struct process* proc = &procs[current_proc->pid + i % PROCS_MAX];
        if (proc->state == PROC_RUNNABLE && proc->pid > 0) {
            next = proc;
            break;
        }
    }

    if (next == current_proc) return;

    __asm__ __volatile__ (
        "csrw sscratch, %[sscratch]\n"
        :
        : [sscratch] "r"((uint32_t) &next->stack[sizeof(next->stack)])
    );

    struct process* prev = current_proc;
    current_proc = next;
    switch_context(&prev->sp, &next->sp);
}

struct process* proc_a;
struct process* proc_b;

void proc_a_entry(void) {
    kprintf("starting process A\n");
    while (1) {
        kputc('A');
        yield();
    }
}

void proc_b_entry(void) {
    kprintf("starting process B\n");
    while (1) {
        kputc('B');
        yield();
    }
}


void kmain() {
    kmemset(__bss, 0, (size_t) __bss_end - (size_t) __bss); // обнуление секции .bss
    WRITE_CSR(stvec, (uint32_t) kernel_entry);
    idle_proc = create_proc((uint32_t) NULL);
    idle_proc->pid = -1;
    current_proc = idle_proc;

    proc_a = create_proc((uint32_t) proc_a_entry);
    proc_b = create_proc((uint32_t) proc_b_entry);
    proc_a_entry();
    while(1) __asm__ __volatile__("wfi");

}
