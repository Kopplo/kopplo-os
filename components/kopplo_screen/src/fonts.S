/* Inter (SIL Open Font License, see fonts/OFL.txt): Latin, Greek and Cyrillic letters only. */
    .section .rodata
    .balign 4
    .global kopplo_font_normal
kopplo_font_normal:
    .incbin "inter-400.ttf"
    .balign 4
    .global kopplo_font_bold
kopplo_font_bold:
    .incbin "inter-600.ttf"
    .balign 4
    .global kopplo_font_end
kopplo_font_end:
#if defined(__linux__) && defined(__ELF__)
    .section .note.GNU-stack,"",%progbits
#endif
