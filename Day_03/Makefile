DISK_ATTR=fd_1.44M
BOCHS_CONF=bochs-$(DISK_ATTR).conf
BOCHS_LOG=bochs-$(DISK_ATTR).log
SimpleOS.img: mbr.bin
	cp ../template/empty_$(DISK_ATTR).img    ./SimpleOS.img
	dd if=./mbr.bin of=./SimpleOS.img bs=512 count=1 seek=0  conv=notrunc
	cp ../template/$(BOCHS_CONF) .
	cp ../template/$(BOCHS_LOG) .
	echo "bochs -f $(BOCHS_CONF) -log $(BOCHS_LOG)" > start.ps1
mbr.bin: mbr.asm
	nasm.exe mbr.asm -o mbr.bin
clean:
	rm SimpleOS.img
	rm mbr.bin
	rm $(BOCHS_CONF)
	rm $(BOCHS_LOG)
