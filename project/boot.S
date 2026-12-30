.set noreorder
.section .start,"ax"
.globl _start
_start:
  mtc0 $zero,$12
  lui $sp,0x803f
  jal run
  addiu $sp,$sp,-32
1: b 1b
  nop
