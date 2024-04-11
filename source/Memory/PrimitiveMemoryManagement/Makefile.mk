SUBMODULE := PrimitiveMemoryManagement
C_UNITS := QueryMemoryInfo CreatePrimitiveMemoryPool KernelPageAllocate
ASM_UNITS := AquireAvailableBit ReleaseOccupiedBit

include $(SOURCE)/include/MakeSubmodule.in.mk