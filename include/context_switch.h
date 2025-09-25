#ifndef CONTEXT_SWITCH_H
#define CONTEXT_SWITCH_H

typedef struct {
    void *rsp, *rbp;
    void *rax, *rbx, *rcx, *rdx;
    void *rsi, *rdi;
    void *r8, *r9, *r10, *r11, *r12, *r13, *r14, *r15;
    void *rip;
} Context;

void save_context(Context *ctx);
void switch_context(Context *ctx);

#endif
