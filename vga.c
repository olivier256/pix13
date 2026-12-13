/*
 * vga.c - Imitation du mode 13h : mémoire vidéo, palette et conversion
 * en pixels 32 bits. Voir vga.h.
 */

#include "vga.h"

uint8_t vga_vram[VGA_WIDTH * VGA_HEIGHT] = {0}; /* noir au départ */

/* Palette déjà convertie en 0xAARRGGBB, prête pour vga_scanout() */
static uint32_t palette[256];

/*
 * Étend une composante de 6 bits (0-63) à 8 bits (0-255) en recopiant ses
 * bits de poids fort dans les bits de poids faible : 0 -> 0, 63 -> 255.
 */
static uint8_t to_8bit(int c) {
	c &= 63;
	return (uint8_t)((c << 2) | (c >> 4));
}

void vga_set_color(int index, int r, int g, int b) {
	/*
	 * On convertit tout de suite au format final (8 bits par composante,
	 * assemblées en 0xAARRGGBB, alpha opaque) : vga_scanout(), appelé à
	 * chaque image, n'a plus qu'à recopier. Les masques (& 255 ici, & 63
	 * dans to_8bit) empêchent une valeur hors limites d'écrire hors du
	 * tableau ou de déborder sur la composante voisine.
	 *
	 * Conversion explicite en uint32_t avant de décaler : sans elle, le
	 * uint8_t serait promu en int (signé), et un décalage qui atteint le
	 * bit 31 serait un comportement indéfini.
	 */
	palette[index & 255] = 0xFF000000u | (uint32_t)to_8bit(r) << 16 |
	                       (uint32_t)to_8bit(g) << 8 | to_8bit(b);
}

/*
 * Fonction auxiliaire de la conversion HSV -> RGB (Wikipédia : « HSL and
 * HSV »), avec 24 teintes au lieu de 360°. Elle joue le rôle du hue2rgb()
 * qu'on trouve dans les implémentations courantes, mais pour un seul canal :
 * elle renvoie son niveau (0 à 4) pour une teinte donnée. La courbe monte,
 * reste au maximum, redescend puis reste à zéro (trapezoidal wave). Rouge,
 * vert et bleu utilisent la même courbe, décalée de 8 teintes (un tiers).
 */
static int hue_to_channel(int hue) {
	hue = (hue % 24 + 24) % 24;
	if (hue < 4)
		return hue; /* monte */
	if (hue < 12)
		return 4; /* maximum */
	if (hue < 16)
		return 16 - hue; /* redescend */
	return 0;
}

void vga_set_default_palette(void) {
	/*
	 * Les valeurs sont celles du BIOS VGA, sur 6 bits. Les 16 couleurs EGA
	 * et les gris sont recopiés de tables ; les 216 teintes (32 à 247) sont
	 * calculées par hue_to_channel() plutôt que recopiées, car elles
	 * suivent une règle simple : même courbe pour chaque bloc, seuls les
	 * niveaux minimum et maximum changent.
	 */
	/* Tables alignées à la main : clang-format ne doit pas y toucher */
	/* clang-format off */
	static const uint8_t ega[16][3] = {
		{ 0,  0,  0}, { 0,  0, 42}, { 0, 42,  0}, { 0, 42, 42},
		{42,  0,  0}, {42,  0, 42}, {42, 21,  0}, {42, 42, 42},
		{21, 21, 21}, {21, 21, 63}, {21, 63, 21}, {21, 63, 63},
		{63, 21, 21}, {63, 21, 63}, {63, 63, 21}, {63, 63, 63}
	};
	static const uint8_t grayscale[16] = {
		0, 5, 8, 11, 14, 17, 20, 24, 28, 32, 36, 40, 45, 50, 56, 63
	};
	/*
	 * Couleurs 32 à 247 : 9 blocs de 24 teintes (bleu, magenta, rouge,
	 * jaune, vert, cyan...), pour 3 luminosités x 3 saturations. Chaque
	 * bloc a ses 5 niveaux, du minimum au maximum.
	 */
	static const uint8_t levels[9][5] = {
		{ 0, 16, 31, 47, 63}, {31, 39, 47, 55, 63}, {45, 49, 54, 58, 63},
		{ 0,  7, 14, 21, 28}, {14, 17, 21, 24, 28}, {20, 22, 24, 26, 28},
		{ 0,  4,  8, 12, 16}, { 8, 10, 12, 14, 16}, {11, 12, 13, 15, 16}
	};
	/* clang-format on */
	int i, bloc, t;

	for (i = 0; i < 16; i++) {
		vga_set_color(i, ega[i][0], ega[i][1], ega[i][2]);
		vga_set_color(16 + i, grayscale[i], grayscale[i], grayscale[i]);
	}
	for (bloc = 0; bloc < 9; bloc++)
		for (t = 0; t < 24; t++) {
			const uint8_t *n = levels[bloc];

			vga_set_color(32 + bloc * 24 + t, n[hue_to_channel(t)],
			              n[hue_to_channel(t - 8)], n[hue_to_channel(t + 8)]);
		}
	for (i = 248; i < 256; i++)
		vga_set_color(i, 0, 0, 0);
}

void vga_scanout(uint32_t *framebuffer) {
	/*
	 * Les couleurs de la palette sont déjà converties (6 -> 8 bits,
	 * assemblage en 0xAARRGGBB) au moment où on les change, dans
	 * vga_set_color() : il ne reste qu'une lecture de tableau par pixel.
	 * vga_vram et framebuffer rangent les pixels dans le même ordre (le
	 * pixel (x, y) est à l'indice y * VGA_WIDTH + x des deux côtés), d'où
	 * une seule boucle. Coût : 64 000 pixels par image, environ 4 millions
	 * par seconde à 60 images/s, négligeable pour un processeur actuel.
	 */
	int i;

	for (i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
		framebuffer[i] = palette[vga_vram[i]];
}
