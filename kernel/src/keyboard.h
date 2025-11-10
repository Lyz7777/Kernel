/**
 * @file keyboard.h
 * @brief Manejador de teclado para sistemas x86
 * @details Implementa la traducción de Scancodes a ASCII
 */

#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <asm.h>
#include <console.h>
#include <irq.h>

// Puertos del controlador de teclado
#define KEYBOARD_DATA_PORT    0x60
#define KEYBOARD_STATUS_PORT  0x64

// Máscaras de bits
#define KEYBOARD_STATUS_OUTPUT_FULL  0x01
#define BREAK_CODE_MASK              0x80

// Scancodes de teclas modificadoras
#define SCANCODE_LSHIFT    0x2A
#define SCANCODE_RSHIFT    0x36
#define SCANCODE_CAPSLOCK  0x3A
#define SCANCODE_LCTRL     0x1D

// Estados de teclas modificadoras (variables globales)
extern int estado_shift;
extern int estado_blq_mayus;
extern int estado_ctrl;

/**
 * @brief Manejador de IRQ del teclado
 * @param state Estado de las interrupciones
 */
void keyboard_irq_handler(interrupt_state *state);

/**
 * @brief Procesa teclas modificadoras (Shift, Caps Lock, Ctrl)
 * @param scancode Código de escaneo de la tecla
 * @param is_break 1 si es evento break, 0 si es make
 */
void procesar_modificadoras(unsigned char scancode, int is_break);

/**
 * @brief Verifica si un scancode corresponde a un carácter imprimible
 * @param scancode Código de escaneo
 * @return 1 si es imprimible, 0 en caso contrario
 */
int es_imprimible(unsigned char scancode);

/**
 * @brief Traduce un scancode a su carácter ASCII correspondiente
 * @param scancode Código de escaneo
 * @return Carácter ASCII correspondiente
 */
char traducir(unsigned char scancode);

#endif // KEYBOARD_H
