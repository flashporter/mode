/* written by tools/port.py --mode translated from the [SWF] metadata and port.json: do not edit */
#include "platform/flash/flash_port.h"

static const FlashKey keys[] = {
	{PORT_BTN_LEFT, 37, NULL, NULL},
	{PORT_BTN_RIGHT, 39, NULL, NULL},
	{PORT_BTN_UP, 38, NULL, NULL},
	{PORT_BTN_DOWN, 40, NULL, NULL},
	{PORT_BTN_B, 88, NULL, NULL},
	{PORT_BTN_A, 88, NULL, NULL},
	{PORT_BTN_Y, 67, NULL, NULL},
	{PORT_BTN_R, 67, NULL, NULL},
	{PORT_BTN_A, 67, "MenuState", NULL},
	{PORT_BTN_START, 32, NULL, NULL},
	{PORT_BTN_START, 13, NULL, NULL},
	{0, 0, NULL, NULL}};
static const char *const languages[] = {"en", "English", NULL};
const FlashGame Flash_game = {"Mode", "Preloader", 640, 480, 0x000000, 24.0, keys, {NULL, NULL, 0}, NULL, false, false, languages};
