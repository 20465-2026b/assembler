.entry MAIN
.entry TARGET
;.extern extLabel
.extern externalFunc
MAIN: .asciz "aBcd a"
DATAB: .db 6, -9, 17, 9
DATAH: .dh 27056, 0, -32431, 3
.dh 1, 1
DATAW: .dw 31, -12, 120056
STRING: .asciz "aBcd"
TARGET: .asciz "a"
