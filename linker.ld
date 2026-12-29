ENTRY(_start)
SECTIONS {
  . = 32M;                                                              /* 4 to 32 MB belong to 32-bit programs, which often run at one address only (WIN_LO in kernel.h) */
  kernel_text_start = .;
  .text   : ALIGN(4K) { *(.multiboot) *(.text*) }
  kernel_text_end = .;
  .rodata : ALIGN(4K) { wasapi_ro = .; *wasapi.o(.rodata*) *shellapi.o(.rodata*) . = ALIGN(8); wasapi_ro_end = .; *(.rodata*) }   /* (their C++ vtables, which programs call through: gate_tables in smp.c) */
  /* C++ global constructors (src/cxxrt.cpp runs them at boot) */
  .init_array : ALIGN(8) { __init_array_start = .; KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*))) KEEP(*(.init_array)) __init_array_end = .; }
  .data   : ALIGN(4K) { *(.data*) }
  .bss    : ALIGN(4K) { *(COMMON) *(.bss*) }
  kernel_end = .;
}
