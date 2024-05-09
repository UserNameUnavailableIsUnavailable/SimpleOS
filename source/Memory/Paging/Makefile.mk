C_UNITS := QueryMemoryInfo AllocateFrame FreeFrame \
	AllocatePageForUser AllocatePageForKernel FreePage  \
	AllocateStackForKernel AllocateStackForUser \
	HandlePageFault
ASM_UNITS := AquireAvailableBit ReleaseOccupiedBit

include $(SOURCE)/include/MakeSubmodule.in.mk