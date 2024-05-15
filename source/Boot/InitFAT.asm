; FAT total 2048 sectors
dd 0x0FFF_FFF8 ; reserved
dd 0xFFFF_FFFF ; end of cluster
dd 0xFFFF_FFFF ; first cluster of root directory
dd 4
dd 5
dd 6
dd 7
dd 8
dd 9
dd 10
dd 11
dd 12
dd 13
dd 14
dd 15
dd 16
dd 17
dd 18
dd 19
dd 20
dd 21
dd 22
dd 23
dd 24
dd 25
dd 26
dd 27
dd 28
dd 29
dd 30
dd 31
dd 32
dd 33
dd 34
dd 35
dd 36
dd 37
dd 38
dd 39
dd 40
dd 41
dd 42
dd 43
dd 44
dd 45
dd 46
dd 47
dd 48
dd 49
dd 50
dd 0xFFFF_FFFF ; first cluster of root directory
times (512 - ($ - $$)) db 0 ; 剩余空间清零