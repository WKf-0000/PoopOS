global loader
extern kmain

MAGIC_NUMBER equ 0x1BADB002
FLAGS        equ 0x0

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd -(MAGIC_NUMBER + FLAGS)

loader:
    mov esp, stack_space
    call kmain
    hlt

section .bss
resb 8192
stack_space:
