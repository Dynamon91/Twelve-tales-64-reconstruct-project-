ENTRY(_start)
SECTIONS {
 . = 0x80000400;
 .text : { KEEP(*(.start)) *(.text*) }
 .rodata : { *(.rodata*) }
 .data : { *(.data*) }
 .bss : { *(.bss*) }
 /DISCARD/ : { *(.MIPS.abiflags) *(.reginfo) *(.comment) *(.note*) *(.pdr) }
}
