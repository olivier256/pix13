/*
 * vga.h - Imitation du mode 13h de la carte VGA : 320x200 pixels, un octet
 * par pixel, qui est un index dans une palette de 256 couleurs.
 *
 * On dessine dans vga_vram, comme dans la mémoire vidéo A000:0000 sous DOS,
 * puis vga_scanout() convertit l'image en pixels 32 bits à travers la palette,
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
 * Change une couleur de la palette : le numéro index (0 à 255) prend la
 * couleur (r, g, b).
 *
 * Ce qu'elle fait
 *   Elle remplace l'entrée index de la palette. Les pixels de vga_vram ne
 *   sont pas touchés : ils gardent leur numéro, mais tous ceux qui portent
 *   ce numéro changent de couleur au prochain vga_scanout().
 *
 * Pourquoi
 *   C'est l'équivalent de la programmation du DAC de la carte VGA : sous
 *   DOS, on écrivait le numéro sur le port 3C8h, puis le rouge, le vert et
 *   le bleu sur le port 3C9h. Changer la palette plutôt que les pixels
 *   permet de modifier toute l'image en quelques écritures : fondus au
 *   noir, cycles de couleurs (eau, feu), clignotements.
 *
 * Paramètres
 *   index   : numéro de la couleur. Seuls les 8 bits de poids faible
 *             comptent (index & 255), comme sur le port 3C8h.
 *   r, g, b : rouge, vert, bleu, sur 6 bits (0 à 63) comme dans le DAC
 *             VGA, et non sur 8 bits (0 à 255) comme aujourd'hui. Seuls les
 *             6 bits de poids faible comptent : 64 donne 0, pas 63.
 */
void vga_set_color(int index, int r, int g, int b);

/*
 * Charge la palette par défaut, celle que le BIOS installe au passage en
 * mode 13h.
 *
 * Ce qu'elle fait
 *   Elle remplit les 256 entrées de la palette :
 *     0 à 15    : les 16 couleurs de l'EGA (voir VGA_BLACK... VGA_WHITE) ;
 *     16 à 31   : 16 niveaux de gris, du noir au blanc ;
 *     32 à 247  : 9 blocs de 24 teintes (bleu, magenta, rouge, jaune, vert,
 *                 cyan et intermédiaires), pour 3 luminosités et
 *                 3 saturations ;
 *     248 à 255 : noir.
 *
 * Pourquoi
 *   Sous DOS, un programme qui ne programmait pas le DAC dessinait avec
 *   cette palette : PIX13 écrivait 4 pour avoir du rouge. La recharger
 *   permet de reprendre tels quels les numéros de couleur de ces
 *   programmes, et d'avoir le même rendu que sous DOSBox.
 *
 * Quand l'appeler
 *   Une fois au démarrage, avant le premier vga_scanout() : jusque-là, la
 *   palette est entièrement noire (et transparente). Puis à nouveau pour
 *   revenir aux couleurs d'origine après des vga_set_color().
 */
void vga_set_default_palette(void);

/*
 * Produit l'image affichable : traduit la mémoire vidéo (vga_vram) en
 * pixels 32 bits, à travers la palette.
 *
 * Ce qu'elle fait
 *   Pour chaque pixel, elle lit l'octet de vga_vram, qui n'est pas une
 *   couleur mais un numéro (0 à 255) dans la palette, et écrit dans
 *   framebuffer la couleur qui porte ce numéro.
 *
 * Pourquoi
 *   Sur un PC, la mémoire vidéo du mode 13h ne contenait que ces numéros.
 *   C'est la carte VGA qui les traduisait en couleurs, au moment de les
 *   envoyer à l'écran : son RAMDAC lisait la VRAM ligne par ligne,
 *   cherchait chaque numéro dans la palette et sortait le signal rouge,
 *   vert, bleu correspondant (le « scanout »). Un écran moderne, et
 *   MiniFB, ne connaissent que des pixels déjà en couleur : cette
 *   traduction doit donc être faite par le programme. Comme sur la vraie
 *   carte, elle a lieu à chaque image, au dernier moment : changer une
 *   couleur de la palette (vga_set_color) change donc, à l'image
 *   suivante, tous les pixels qui portent ce numéro, sans redessiner la
 *   VRAM. C'est ce qui permet les fondus et les cycles de couleurs.
 *
 * Quand l'appeler
 *   Une fois par image, après avoir fini de dessiner dans vga_vram et
 *   juste avant de passer framebuffer à mfb_update_ex(). On peut écrire
 *   dans vga_vram à tout moment entre deux appels : contrairement à la
 *   vraie carte, l'image est traduite d'un bloc, sans risque de voir une
 *   image à moitié dessinée.
 *
 * Paramètre
 *   framebuffer : tableau d'au moins VGA_WIDTH * VGA_HEIGHT pixels, rangés
 *   ligne par ligne comme vga_vram. Chaque pixel est écrit au format
 *   0xAARRGGBB attendu par MiniFB, avec un alpha à 0xFF (opaque). Ni
 *   vga_vram ni la palette ne sont modifiées.
 */
void vga_scanout(uint32_t *framebuffer);

#endif
