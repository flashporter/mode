/* Mode: the title screen's three mouse buttons are not drawn (as the hand port, game/port.c hidden()):
   two only open web pages and the third only makes a sound, and the console has no mouse pointer.
   ADAPTATION: the game is started with A (port.json / game/port.c keys). */
#include "platform/flash/port_hooks.h"

/* FlxG.state, NULL while the preloader runs (FlxG._game is not made yet: the getter would throw #1009) */
static FlxState *Mode_state(void)
{
	return FlxG__game != NULL ? FlxG__game->_state : NULL;
}

/* as2c-base: 8f56f8237596 */
void FlxButton_draw(FlxButton *self)
{
	FlxState *state = Mode_state();
	if (state != NULL && as3_is(state, &MenuState_class)) {
		return;
	}
	FlxButton_draw__base(self);
}
