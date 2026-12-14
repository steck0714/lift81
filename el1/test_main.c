// SPDX-License-Identifier: GPL-2.0
#include <stdint.h>

uint64_t chained;
static int fails;
static uint64_t m[2] __attribute__((aligned(16)));

static void puts_(const char *s) { while (*s) *(volatile uint32_t *)0x09000000 = *s++; }
static void check(int ok, const char *name)
{
    puts_(ok ? "ok   " : "FAIL "); puts_(name); puts_("\n");
    fails += !ok;
}
#define LSE ".arch_extension lse\n"

int main(void)
{
    uint64_t a, b, keep = 0x1122334455667788ULL;

    m[0] = 5;
    __asm__ volatile(LSE "ldaddal %w2, %w0, [%1]" : "=&r"(a) : "r"(m), "r"(7ULL) : "memory");
    check(a == 5 && m[0] == 12, "ldaddal w");

    __asm__ volatile(LSE "swpal %2, %0, [%1]" : "=&r"(a) : "r"(m), "r"(keep) : "memory");
    check(a == 12 && m[0] == keep, "swpal x");

    a = keep;
    __asm__ volatile(LSE "casal %0, %2, [%1]" : "+r"(a) : "r"(m), "r"(1ULL) : "memory");
    check(a == keep && m[0] == 1, "casal match");
    a = 99;
    __asm__ volatile(LSE "casal %0, %2, [%1]" : "+r"(a) : "r"(m), "r"(2ULL) : "memory");
    check(a == 1 && m[0] == 1, "casal mismatch");

    m[0] = 10; m[1] = 20;
    register uint64_t x2 __asm__("x2") = 0, x3 __asm__("x3") = 0;
    register uint64_t x4 __asm__("x4") = 30, x5 __asm__("x5") = 40;
    __asm__ volatile(LSE "caspal x2, x3, x4, x5, [%2]" : "+r"(x2), "+r"(x3)
                     : "r"(m), "r"(x4), "r"(x5) : "memory");
    check(x2 == 10 && x3 == 20 && m[0] == 10 && m[1] == 20, "caspal mismatch");
    x2 = 10; x3 = 20; x4 = 30; x5 = 40;   /* レジスタ指定変数は関数呼び出しで壊れる */
    __asm__ volatile(LSE "caspal x2, x3, x4, x5, [%2]" : "+r"(x2), "+r"(x3)
                     : "r"(m), "r"(x4), "r"(x5) : "memory");
    check(m[0] == 30 && m[1] == 40, "caspal match");

    /* SP をベースにする命令 (SPx と SP0)、フラグの保存 */
    __asm__ volatile(LSE
        "sub sp, sp, #16\n mov %0, #3\n str %0, [sp]\n"
        "cmp xzr, xzr\n ldadd %0, %1, [sp]\n cset %0, eq\n ldr %1, [sp]\n add sp, sp, #16"
        : "=&r"(a), "=&r"(b) :: "memory", "cc");
    check(a == 1 && b == 6, "rn=sp (SPx), flags kept");

    static uint64_t st0[512] __attribute__((aligned(16)));
    __asm__ volatile(LSE
        "msr sp_el0, %2\n msr spsel, #0\n"
        "mov %0, #4\n str %0, [sp]\n ldadd %0, %0, [sp]\n ldr %1, [sp]\n"
        "msr spsel, #1"
        : "=&r"(a), "=&r"(b) : "r"(&st0[510]) : "memory");
    check(b == 8, "rn=sp (SP0)");

    /* 自然アラインでない LSE はエミュレートせず、元のハンドラへ渡す (メモリは触らない) */
    uint64_t before = chained;
    m[0] = 5;
    __asm__ volatile(LSE "ldaddal %w2, %w0, [%1]" : "=&r"(a) : "r"((uintptr_t)m + 1), "r"(7ULL) : "memory");
    check(chained == before + 1 && m[0] == 5, "unaligned LSE is chained, memory untouched");

    __asm__ volatile("mov %0, %1\n udf #0" : "=&r"(a) : "r"(keep) : "memory");
    check(chained == before + 2 && a == keep, "non-LSE undefined is chained");

    puts_(fails ? "RESULT: FAIL\n" : "RESULT: PASS\n");
    return 0;
}
