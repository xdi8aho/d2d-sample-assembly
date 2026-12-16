;============================================================
; quicksort_rdrand_safe.asm  (单段完整版)
; x64 Windows ABI
; 入口: rbx = arr (1024 个 uint64, 8字节对齐)
; 无递归, 显式栈, rdrand 失败上限16次退化0, 无 div
; 调用: mov rbx, 数组地址 ; call sort_1024
;============================================================

    push    rbx
    push    rsi
    push    rdi
    push    r12
    push    r13
    push    r14
    push    r15
    sub     rsp, 428h           ; 7*8=56 + 0x428=1064 -> 1120, 16字节对齐

    xor     r15, r15            ; 显式栈项数 = 0
    mov     qword  [rsp + 0x20 + 0], 0
    mov     qword  [rsp + 0x20 + 8], 1023
    mov     r15, 1

.main_loop:
    call display_list
    test    r15, r15
    jz      .done

    dec     r15
    mov     rax, r15
    shl     rax, 4
    mov     r12, [rsp + 0x20 + rax + 0]     ; left
    mov     r13, [rsp + 0x20 + rax + 8]     ; right

    cmp     r12, r13
    jge     .main_loop

    ;---- 随机 pivot 下标 [left,right] ----
    mov     r14, r13
    sub     r14, r12
    inc     r14                             ; range = right-left+1 (1..1024)

    ; 掩码 = next_pow2(range)-1
    mov     rax, r14
    dec     rax
    mov     rcx, rax
    shr     rcx, 1
    or      rax, rcx
    mov     rcx, rax
    shr     rcx, 2
    or      rax, rcx
    mov     rcx, rax
    shr     rcx, 4
    or      rax, rcx
    mov     rcx, rax
    shr     rcx, 8
    or      rax, rcx
    mov     rcx, rax
    shr     rcx, 16
    or      rax, rcx
    mov     rdx, rax                        ; rdx = mask

    mov     ecx, 16                         ; 重试上限
.rnd_loop:
    rdrand  rax
    jnc     .rnd_fail
    and     rax, rdx
    cmp     rax, r14
    jb      .rnd_ok
.rnd_fail:
    dec     ecx
    jnz     .rnd_loop
    xor     eax, eax                        ; 失败退化偏移 0
.rnd_ok:
    add     rax, r12                        ; pivot_idx = left + offset
    mov     r14, rax                        ; r14 = pivot_idx

    ; 交换 arr[left] 与 arr[pivot_idx]
    mov     rax, [rbx + r12*8]
    mov     rcx, [rbx + r14*8]
    mov     [rbx + r12*8], rcx
    mov     [rbx + r14*8], rax

    ;---- Hoare 分区 ----
    mov     r14, [rbx + r12*8]              ; pivot value
    mov     rsi, r12                        ; i = left
    mov     rdi, r13                        ; j = right

.h_loop:
    cmp     rsi, rdi
    jg      .h_done
    mov     rax, [rbx + rsi*8]
    cmp     rax, r14
    jae     .h_i_done
    inc     rsi
    jmp     .h_loop
.h_i_done:
    cmp     rsi, rdi
    jg      .h_done
    mov     rax, [rbx + rdi*8]
    cmp     rax, r14
    jbe     .h_j_done
    dec     rdi
    jmp     .h_i_done
.h_j_done:
    cmp     rsi, rdi
    jg      .h_done
    mov     rax, [rbx + rsi*8]
    mov     rcx, [rbx + rdi*8]
    mov     [rbx + rsi*8], rcx
    mov     [rbx + rdi*8], rax
    inc     rsi
    dec     rdi
    jmp     .h_loop

.h_done:
    ; 分割点 rdi: 左区 [left, rdi], 右区 [rdi+1, right]

    ; push 右区
    lea     rax, [rdi + 1]
    cmp     rax, r13
    jg      .no_right
    mov     rcx, r15
    shl     rcx, 4
    mov     [rsp + 0x20 + rcx + 0], rax
    mov     [rsp + 0x20 + rcx + 8], r13
    inc     r15
.no_right:

    ; push 左区
    cmp     r12, rdi
    jg      .no_left
    mov     rcx, r15
    shl     rcx, 4
    mov     [rsp + 0x20 + rcx + 0], r12
    mov     [rsp + 0x20 + rcx + 8], rdi
    inc     r15
.no_left:

    jmp     .main_loop

.done:
    add     rsp, 428h
    pop     r15
    pop     r14
    pop     r13
    pop     r12
    pop     rdi
    pop     rsi
    pop     rbx