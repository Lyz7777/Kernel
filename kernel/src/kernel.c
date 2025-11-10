/**
 * @file
 * @ingroup kernel_code
 * @brief Manejador de teclado para mostrar combinaciones y ASCII con formato elegante.
 */

#include <asm.h>
#include <console.h>
#include <irq.h>
#include <kmem.h>
#include <paging.h>
#include <pci.h>
#include <pm.h>
#include <physmem.h>
#include <stdlib.h>
#include <string.h>

/* ----------------------------------------------------------
   Manejo de teclado: muestra combinaciones Shift / Mayus (Caps)
   con el formato: [SH - A] ascii: 65  o  [M - A] ascii: 65
   ---------------------------------------------------------- */

/* Estados de teclas modificadoras */
static int shift_activo = 0;
static int mayus_activo = 0;

/* Mapas de scancodes (layout inglés) */
static const char mapa_normal[128] = {
    0, 27,'1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n', 0,
    'a','s','d','f','g','h','j','k','l',';','\'','`', 0,'\\',
    'z','x','c','v','b','n','m',',','.','/', 0,'*', 0,' ',0
};

static const char mapa_shift[128] = {
    0, 27,'!','@','#','$','%','^','&','*','(',')','_','+', '\b',
    '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n', 0,
    'A','S','D','F','G','H','J','K','L',':','"','~', 0,'|',
    'Z','X','C','V','B','N','M','<','>','?', 0,'*', 0,' ',0
};

/* Devuelve el carácter ASCII según estado Shift / Mayus */
static char traducir_tecla(unsigned char code) {
    char c = shift_activo ? mapa_shift[code] : mapa_normal[code];
    if (!c) return 0;

    /* Si es letra, aplicar la lógica de mayúsculas/minúsculas */
    if (c >= 'a' && c <= 'z') {
        if (mayus_activo ^ shift_activo)
            c -= 32; // convertir a mayúscula
    } else if (c >= 'A' && c <= 'Z') {
        if (mayus_activo ^ shift_activo)
            c += 32; // convertir a minúscula
    }

    return c;
}

/* Rutina de atención del teclado (IRQ1) */
void keyboard_handler(interrupt_state *state) {
    unsigned char status, scancode;

    /* Esperar hasta que el buffer de salida tenga datos (bit 0 en 1) */
    do {
        status = inb(0x64);
    } while (!(status & 1));

    scancode = inb(0x60);
    int es_break = scancode & 0x80;
    scancode &= 0x7F; // limpiar bit 7

    /* Detectar y actualizar estados */
    switch (scancode) {
        case 0x2A: case 0x36: // Shift izq / der
            shift_activo = !es_break;
            return;
        case 0x3A: // CapsLock
            if (!es_break) mayus_activo = !mayus_activo;
            return;
        /* Ignorar otras teclas modificadoras */
        case 0x1D: case 0x38: case 0xE038: case 0xE01D:
            return;
        default:
            break;
    }

    /* Solo procesar make codes (tecla presionada) */
    if (es_break) return;

    char tecla = traducir_tecla(scancode);
    if (!tecla) return;

    /* Mostrar según combinación activa */
    if (shift_activo)
        console_printf("[SH - %c] ascii: %d\n", tecla, (int)tecla);
    else if (mayus_activo)
        console_printf("[M - %c] ascii: %d\n", tecla, (int)tecla);
    else
        console_printf("[m - %c] ascii: %d\n", tecla, (int)tecla);
}

/* ----------------------------------------------------------
   Función principal del kernel
   ---------------------------------------------------------- */
void cmain() {
    setup_console();
    setup_physical_memory();
    setup_interrupts();

    install_irq_handler(1, keyboard_handler);

    setup_paging();
    setup_kmem();
    setup_pci();

    console_printf("Kernel iniciado correctamente.\n");
    console_printf("Presiona teclas para probar combinaciones [Shift + key], [Bloq mayus + Key].\n");
}
