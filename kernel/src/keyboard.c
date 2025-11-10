/**
 * @file keyboard.c
 * @brief Implementación del manejador de teclado
 */

#include "keyboard.h"

// Variables globales para conservar el estado entre pulsaciones
int estado_shift = 0;
int estado_blq_mayus = 0;
int estado_ctrl = 0;

// Mapa de teclado sin modificadores (scancode -> ASCII)
char mapa_normal[] = {
    0,    // 0x00 - no usado
    0,    // 0x01 - ESC
    '1',  // 0x02
    '2',  // 0x03
    '3',  // 0x04
    '4',  // 0x05
    '5',  // 0x06
    '6',  // 0x07
    '7',  // 0x08
    '8',  // 0x09
    '9',  // 0x0A
    '0',  // 0x0B
    '-',  // 0x0C
    '=',  // 0x0D
    '\b', // 0x0E - Backspace
    '\t', // 0x0F - Tab
    'q',  // 0x10
    'w',  // 0x11
    'e',  // 0x12
    'r',  // 0x13
    't',  // 0x14
    'y',  // 0x15
    'u',  // 0x16
    'i',  // 0x17
    'o',  // 0x18
    'p',  // 0x19
    '[',  // 0x1A
    ']',  // 0x1B
    '\n', // 0x1C - Enter
    0,    // 0x1D - Ctrl izquierdo
    'a',  // 0x1E
    's',  // 0x1F
    'd',  // 0x20
    'f',  // 0x21
    'g',  // 0x22
    'h',  // 0x23
    'j',  // 0x24
    'k',  // 0x25
    'l',  // 0x26
    ';',  // 0x27
    '\'', // 0x28
    '`',  // 0x29
    0,    // 0x2A - Shift izquierdo
    '\\', // 0x2B
    'z',  // 0x2C
    'x',  // 0x2D
    'c',  // 0x2E
    'v',  // 0x2F
    'b',  // 0x30
    'n',  // 0x31
    'm',  // 0x32
    ',',  // 0x33
    '.',  // 0x34
    '/',  // 0x35
    0,    // 0x36 - Shift derecho
    '*',  // 0x37 - Teclado numérico
    0,    // 0x38 - Alt
    ' ',  // 0x39 - Espacio
    0,    // 0x3A - Caps Lock
};

// Mapa de teclado con Shift presionado
char mapa_shift[] = {
    0,    // 0x00
    0,    // 0x01 - ESC
    '!',  // 0x02
    '@',  // 0x03
    '#',  // 0x04
    '$',  // 0x05
    '%',  // 0x06
    '^',  // 0x07
    '&',  // 0x08
    '*',  // 0x09
    '(',  // 0x0A
    ')',  // 0x0B
    '_',  // 0x0C
    '+',  // 0x0D
    '\b', // 0x0E - Backspace
    '\t', // 0x0F - Tab
    'Q',  // 0x10
    'W',  // 0x11
    'E',  // 0x12
    'R',  // 0x13
    'T',  // 0x14
    'Y',  // 0x15
    'U',  // 0x16
    'I',  // 0x17
    'O',  // 0x18
    'P',  // 0x19
    '{',  // 0x1A
    '}',  // 0x1B
    '\n', // 0x1C - Enter
    0,    // 0x1D - Ctrl
    'A',  // 0x1E
    'S',  // 0x1F
    'D',  // 0x20
    'F',  // 0x21
    'G',  // 0x22
    'H',  // 0x23
    'J',  // 0x24
    'K',  // 0x25
    'L',  // 0x26
    ':',  // 0x27
    '"',  // 0x28
    '~',  // 0x29
    0,    // 0x2A - Shift izquierdo
    '|',  // 0x2B
    'Z',  // 0x2C
    'X',  // 0x2D
    'C',  // 0x2E
    'V',  // 0x2F
    'B',  // 0x30
    'N',  // 0x31
    'M',  // 0x32
    '<',  // 0x33
    '>',  // 0x34
    '?',  // 0x35
    0,    // 0x36 - Shift derecho
    '*',  // 0x37
    0,    // 0x38 - Alt
    ' ',  // 0x39 - Espacio
    0,    // 0x3A - Caps Lock
};

void procesar_modificadoras(unsigned char scancode, int is_break) {
    // Shift izquierdo o derecho
    if (scancode == SCANCODE_LSHIFT || scancode == SCANCODE_RSHIFT) {
        estado_shift = !is_break; // Activar en make, desactivar en break
    }
    
    // Caps Lock (solo se activa en evento make, toggle)
    if (scancode == SCANCODE_CAPSLOCK && !is_break) {
        estado_blq_mayus = !estado_blq_mayus; // Alternar estado
    }
    
    // Ctrl
    if (scancode == SCANCODE_LCTRL) {
        estado_ctrl = !is_break;
    }
}

int es_imprimible(unsigned char scancode) {
    // Verificar si el scancode está en el rango válido de mapas
    if (scancode >= sizeof(mapa_normal)) {
        return 0;
    }
    
    // Verificar si tiene un carácter ASCII asignado (no es 0)
    return mapa_normal[scancode] != 0;
}

char traducir(unsigned char scancode) {
    char ascii = 0;
    
    // Verificar límites
    if (scancode >= sizeof(mapa_normal)) {
        return 0;
    }
    
    // Seleccionar el mapa apropiado
    if (estado_shift) {
        ascii = mapa_shift[scancode];
    } else {
        ascii = mapa_normal[scancode];
        
        // Aplicar mayúsculas si Caps Lock está activo y es letra
        if (estado_blq_mayus && ascii >= 'a' && ascii <= 'z') {
            ascii = ascii - 'a' + 'A'; // Convertir a mayúscula
        }
    }
    
    return ascii;
}

void keyboard_irq_handler(interrupt_state *state) {
    unsigned char status;
    unsigned char code;
    int is_break = 0;
    char ascii;
    
    // Leer registro de estado del controlador (puerto 0x64)
    status = inb(KEYBOARD_STATUS_PORT);
    
    // Verificar si hay datos disponibles (bit 0 = 1)
    if ((status & KEYBOARD_STATUS_OUTPUT_FULL) == 0) {
        return; // No hay datos, salir
    }
    
    // Leer el scancode del puerto de datos (0x60)
    code = inb(KEYBOARD_DATA_PORT);
    
    // Verificar si es un código break (bit 7 = 1)
    if (code & BREAK_CODE_MASK) {
        // Restar 0x80 para obtener el scancode original
        code = code - BREAK_CODE_MASK;
        is_break = 1;
    }
    
    // Procesar teclas modificadoras
    procesar_modificadoras(code, is_break);
    
    // Solo imprimir si:
    // 1. Es un evento break (tecla liberada)
    // 2. El código corresponde a un carácter imprimible
    if (is_break && es_imprimible(code)) {
        ascii = traducir(code);
        
        // Imprimir el carácter
        if (ascii != 0) {
            console_putchar(ascii);
        }
    }
}
