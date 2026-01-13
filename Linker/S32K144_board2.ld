/* Linker script for S32K144 - Board 2 ADC & LED Control */
/* Flash: 512KB, RAM: 64KB */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 512K
    RAM (rwx)   : ORIGIN = 0x1FFF0000, LENGTH = 64K
}

ENTRY(Reset_Handler)

SECTIONS
{
    /* Interrupt vector table */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* Program code */
    .text :
    {
        . = ALIGN(4);
        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)
        *(.glue_7)
        *(.glue_7t)
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* ARM exception unwinding */
    .ARM.extab :
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > FLASH

    .ARM.exidx :
    {
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    } > FLASH

    /* Initialized data */
    .data : AT(_etext)
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM

    /* Uninitialized data */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* Stack */
    .stack :
    {
        . = ALIGN(8);
        _sstack = .;
        . = . + 0x2000; /* 8KB stack */
        _estack = .;
    } > RAM

    /* Heap */
    .heap :
    {
        . = ALIGN(8);
        _sheap = .;
        . = . + 0x2000; /* 8KB heap */
        _eheap = .;
    } > RAM
}
