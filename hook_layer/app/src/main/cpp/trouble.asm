.global trouble
.text
.align 2

trouble:
    adrp    x0, external_data
    add     x0, x0, :lo12:external_data
    adr     x1, local_table
    ldr     x2, literal_pool_val
    ldrsw   x3, signed_literal_val

    b .SKIP_NOPS
    nop
    nop
    nop
    nop
    nop
.SKIP_NOPS:
    ret

.align 3
local_table:
    .word   0x10, 0x20, 0x30, 0x40
literal_pool_val:
    .quad   0xDEADBEEFCAFEBABE
signed_literal_val:
    .word   0xFFFF8000

    .data
    .align 3
    external_data:
        .quad   0x1122334455667788