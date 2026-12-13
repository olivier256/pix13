# PIX13

Portage sur macOS d'un petit programme DOS en Turbo C, qui passait en mode 13h (320×200, 256 couleurs) pour afficher un pixel rouge au centre de l'écran.

Cette version reproduit le mode 13h dans une fenêtre, avec [MiniFB](https://github.com/emoon/minifb) :

- une mémoire vidéo de 320×200 octets, un par pixel, comme à l'adresse A000:0000 sous DOS ;
- la palette VGA par défaut de 256 couleurs, celle que charge le BIOS ;
- une image agrandie trois fois (fenêtre de 960×600), sans lissage.

## Compiler et lancer

Il faut les outils de développement d'Apple (`xcode-select --install`) et CMake.

```sh
git clone --recurse-submodules https://github.com/olivier256/pix13.git
cd pix13
make run
```

Si le dépôt a été cloné sans `--recurse-submodules`, il faut d'abord récupérer MiniFB avec `git submodule update --init`.

Pour fermer la fenêtre : Cmd+W, Cmd+Q, Échap ou le bouton rouge.

## Fichiers

| Fichier | Rôle |
|---|---|
| `pix13.c` | Le programme : ouvre la fenêtre, dessine le pixel, affiche les images. |
| `vga.h`, `vga.c` | Imitation du mode 13h : mémoire vidéo, palette, conversion en pixels 32 bits. |
| `macos_app.h`, `macos_app.m` | Ce que MiniFB ne fait pas sur Mac : menus (Cmd+W, Cmd+Q) et barre de titre opaque. |
| `minifb/` | MiniFB, en sous-module git. |
| `CMakeLists.txt`, `Makefile` | Compilation : `make`, `make run`, `make clean`. |
