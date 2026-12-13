/*
 * macos_app.m - Menus et barre de titre, en Objective-C (Cocoa). Voir
 * macos_app.h.
 *
 * Les deux commandes de menu envoient performClose: à la fenêtre active,
 * comme un clic sur son bouton rouge : MiniFB voit la fenêtre se fermer et
 * mfb_update_ex() renvoie une valeur négative. Le programme n'ayant qu'une
 * fenêtre, « Quitter » fait la même chose que « Fermer », et main() se
 * termine normalement.
 */

#import <Cocoa/Cocoa.h>
#include "macos_app.h"

static void add_menu(NSMenu *menu_bar, NSString *title, NSString *item_title,
                     NSString *key) {
	NSMenuItem *bar_item = [[NSMenuItem alloc] init];
	NSMenu *menu = [[NSMenu alloc] initWithTitle:title];

	/* Sans cible (target nil), l'action va à la fenêtre active */
	[menu addItemWithTitle:item_title
	                action:@selector(performClose:)
	         keyEquivalent:key];
	[bar_item setSubmenu:menu];
	[menu_bar addItem:bar_item];
}

void macos_app_setup(const char *app_name) {
	@autoreleasepool {
		NSString *name = [NSString stringWithUTF8String:app_name];
		NSMenu *menu_bar = [[NSMenu alloc] init];

		/* Le premier menu est toujours affiché sous le nom de l'application */
		add_menu(menu_bar, name, [@"Quitter " stringByAppendingString:name],
		         @"q");
		add_menu(menu_bar, @"Fenêtre", @"Fermer", @"w");
		[NSApp setMainMenu:menu_bar];

		for (NSWindow *window in [NSApp windows])
			[window setBackgroundColor:[NSColor windowBackgroundColor]];
	}
}
