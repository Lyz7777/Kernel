# Makefile para Taller 08

.PHONY: all clean run

all:
	@echo "Compilando kernel..."
	$(MAKE) -C kernel
	@echo "Kernel compilado en kernel/build/kernel"

clean:
	@echo "Limpiando..."
	$(MAKE) -C kernel clean

run:
	@echo "====================================="
	@echo "Ejecutando kernel..."
	@echo "Presiona Ctrl+C para salir"
	@echo "====================================="
	qemu-system-i386 -kernel kernel/build/kernel -serial stdio
