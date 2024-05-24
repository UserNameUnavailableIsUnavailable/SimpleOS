;db "SimpleOS   " ; DIR_Name
;db 0x10 ; DIR_Attr
;db 0 ; DIR_NTRes
;db 0 ; DIR_CrtTimeTenth
;dw 0 ; DIR_CrtTime
;dw 0 ; DIR_CrtDate
;dw 0 ; DIR_LstAccDate
;dw 0 ; DIR_FstClusHI
;dw 0 ; DIR_WrtTime
;dw 0 ; DIR_WrtDate
;dw 3 ; DIR_FstClusLO
;dd 98304
db "SimpleOSout" ; DIR_Name
db 0x00 ; DIR_Attr
db 0 ; DIR_NTRes
db 0 ; DIR_CrtTimeTenth
dw 0 ; DIR_CrtTime
dw 0 ; DIR_CrtDate
dw 0 ; DIR_LstAccDate
dw 0 ; DIR_FstClusHI
dw 0 ; DIR_WrtTime
dw 0 ; DIR_WrtDate
dw 3 ; DIR_FstClusLO
dd 98304; DIR_FileSize; DIR_FileSize