/*
 * vga.h - Imitation du mode 13h de la carte VGA : 320x200 pixels, un octet
 * par pixel, qui est un index dans une palette de 256 couleurs.
 *
 * On dessine dans vga_vram, comme dans la mémoire vidéo A000:0000 sous DOS,
 * puis vga_render() convertit l'image en pixels 32 bits à travers la palette,
 * comme le faisait la carte à chaque balayage de l'écran.
 */

#ifndef VGA_H
#define VGA_H

#include <stdint.h>

#define VGA_WIDTH  320
#define VGA_HEIGHT 200

/*
 * Les 16 premières couleurs de la palette par défaut, celles de l'EGA.
 * Mêmes noms que l'enum COLORS de <conio.h> sous Turbo C, préfixés par VGA_.
 */
/* clang-format off */
enum {
	VGA_BLACK, VGA_BLUE, VGA_GREEN, VGA_CYAN,
	VGA_RED, VGA_MAGENTA, VGA_BROWN, VGA_LIGHTGRAY,
	VGA_DARKGRAY, VGA_LIGHTBLUE, VGA_LIGHTGREEN, VGA_LIGHTCYAN,
	VGA_LIGHTRED, VGA_LIGHTMAGENTA, VGA_YELLOW, VGA_WHITE
};
/* clang-format on */

/* Mémoire vidéo : un index de couleur (0 à 255) par pixel */
extern uint8_t vga_vram[VGA_WIDTH * VGA_HEIGHT];

/*
 * Change une couleur de la palette. Comme le DAC VGA (ports 3C8h/3C9h),
 * chaque composante est sur 6 bits (0 à 63).
 */
void vga_set_color(int index, int r, int g, int b);

/* Charge la palette par défaut, celle du BIOS au passage en mode 13h */
void vga_set_default_palette(void);

/*
 * Convertit vga_vram en pixels 32 bits 0xAARRGGBB, le format de MiniFB.
 * framebuffer doit contenir VGA_WIDTH * VGA_HEIGHT pixels.
 */
void vga_render(uint32_t *framebuffer);

#endif
