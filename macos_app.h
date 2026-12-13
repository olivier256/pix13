/*
 * macos_app.h - Ce que MiniFB ne fait pas pour qu'une fenêtre se comporte
 * comme celle d'une application Mac ordinaire.
 *
 * 1. Barre de menus. MiniFB ne crée pas de menu, donc Cmd+W et Cmd+Q ne
 *    font rien. On ne peut pas non plus les détecter dans la fonction de
 *    rappel du clavier : MiniFB y indique la position physique de la touche
 *    (celle d'un clavier QWERTY), pas la lettre imprimée dessus. Sur un
 *    clavier AZERTY, Cmd+W y arrive donc comme Cmd+Z. Les raccourcis d'un
 *    menu, eux, suivent la disposition du clavier choisie dans macOS.
 *
 * 2. Barre de titre. MiniFB donne à la fenêtre un fond transparent
 *    (clearColor). Le contenu le recouvre, mais pas la barre de titre, qui
 *    devient transparente et laisse passer les clics : on ne peut plus
 *    déplacer la fenêtre. On remet le fond standard des fenêtres.
 */

#ifndef MACOS_APP_H
#define MACOS_APP_H

/*
 * Installe un menu d'application (« Quitter <app_name> », Cmd+Q) et un menu
 * Fenêtre (« Fermer », Cmd+W), et corrige la barre de titre des fenêtres.
 * À appeler après mfb_open(), qui crée l'application Cocoa et la fenêtre.
 */
void macos_app_setup(const char *app_name);

#endif
