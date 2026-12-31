ENTRY(_start)
SECTIONS {
 . = 0x80000400;
 .text : { KEEP(*(.start)) *(.text*) }
 .rodata : { *(.rodata*) }
 .data : { *(.data*) }
 .bss : { *(.bss*) }
 .loft 0x803a0000 : { __loft_start = .; *(.loft) . = ALIGN(16); __loft_end = .; }
 ASSERT(SIZEOF(.loft)<=0x5000, "Loft materials too large")
 /DISCARD/ : { *(.MIPS.abiflags) *(.reginfo) *(.comment) *(.note*) *(.pdr) }
}
