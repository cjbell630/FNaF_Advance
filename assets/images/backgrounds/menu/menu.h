
//{{BLOCK(menu_background)

//======================================================================
//
//	menu_background, 512x512@4, 
//	+ palette 16 entries, not compressed
//	+ 763 tiles (t|f|p reduced) not compressed
//	+ regular map (in SBBs), not compressed, 64x64 
//	Total size: 32 + 24416 + 8192 = 32640
//
//	Time-stamp: 2026-12-04, 16:31:12
//	Exported by Cearn's GBA Image Transmogrifier, v0.8.3
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_MENU_BACKGROUND_H
#define GRIT_MENU_BACKGROUND_H

#define menu_backgroundTilesLen 24416
extern const unsigned short menu_backgroundTiles[12208];

#define menu_backgroundMapLen 8192
extern const unsigned short menu_backgroundMap[4096];

#define menu_backgroundPalLen 32
extern const unsigned short menu_backgroundPal[16];

#endif // GRIT_MENU_BACKGROUND_H

//}}BLOCK(menu_background)
