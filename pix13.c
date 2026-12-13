/*
 * pix13.c - Équivalent macOS de PIX13 (DOS, mode 13h) avec MiniFB :
 * un pixel rouge au centre d'un écran 320x200. Sous DOS, une touche
 * quelconque quittait ; ici, comme toute application Mac, on ferme la
 * fenêtre avec Cmd+W ou on quitte avec Cmd+Q (voir macos_app.h).
 *
 * Le module vga imite le mode 13h : on dessine dans vga_vram (un octet par
 * pixel), et vga_render() le convertit en pixels 32 bits pour MiniFB.
 */

#include <stddef.h>
#include <stdint.h>
#include <MiniFB.h>
#include "vga.h"
#ifdef __APPLE__
#include "macos_app.h"
#endif

#define ZOOM 3 /* fenêtre 960x600, pixels agrandis sans lissage */

static uint32_t framebuffer[VGA_WIDTH * VGA_HEIGHT]; /* 32 bits par pixel, pour MiniFB */

int main(void) {
	struct mfb_window *window;
	int x = VGA_WIDTH / 2;
	int y = VGA_HEIGHT / 2;

	window = mfb_open("PIX13", VGA_WIDTH * ZOOM, VGA_HEIGHT * ZOOM);
	if (window == NULL)
		return 1;
#ifdef __APPLE__
	macos_app_setup("PIX13");
#endif
	vga_set_default_palette();

	vga_vram[y * VGA_WIDTH + x] = VGA_RED;  /* comme screen[y * LARGEUR + x] = ROUGE */

	/*
	 * Boucle obligatoire : mfb_update_ex affiche le tampon (étiré à la
	 * taille de la fenêtre) et traite les événements (clavier, fermeture).
	 * Elle renvoie une valeur négative quand la fenêtre est fermée ; MiniFB
	 * a alors déjà libéré la fenêtre, il ne faut plus l'utiliser.
	 */
	do {
		vga_render(framebuffer);
		if (mfb_update_ex(window, framebuffer, VGA_WIDTH, VGA_HEIGHT) < 0)
			break;
	} while (mfb_wait_sync(window));  /* attend la prochaine image (~60 Hz) */

	return 0;
}
