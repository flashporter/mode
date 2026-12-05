/* Mode: what the hand port (game/port.c depth, hidden) did, around Flixel's own FlxSprite.draw.
   ADAPTATION: Flash has no stereo picture and no second screen. */
#include "platform/flash/port_hooks.h"

/* FlxG.state, NULL while the preloader runs (FlxG._game is not made yet: the getter would throw #1009) */
static FlxState *Mode_state(void)
{
	return FlxG__game != NULL ? FlxG__game->_state : NULL;
}

/* 3D: the level is a wall behind the screen, spawners sit on it, the fight happens on the screen
   plane, bullets and flying scrap come towards the player, the HUD floats in front.
   -1 = out of the screen, 0 = on it, +1 = far away */
static float Mode_depth(FlxSprite *self)
{
	FlxState *state = Mode_state();
	if (as3_is(self, &FlxParticle_class)) {
		if (state != NULL && as3_is(state, &PlayState_class)) {
			return self->width > 6 ? -0.5f : -0.3f; /* spawner scrap / small scrap and jet puffs */
		}
		/* title and victory screens: the pieces fly in four layers, most of them out of the screen */
		static const float layers[] = {-0.9f, -0.5f, -0.1f, 0.4f};
		return layers[((uintptr_t)self >> 4) % 4];
	}
	if (as3_is(self, &FlxTileblock_class)) {
		return 0.5f;
	}
	if (as3_is(self, &Spawner_class)) {
		return 0.35f;
	}
	if (as3_is(self, &Bullet_class) || as3_is(self, &EnemyBullet_class)) {
		return -0.15f;
	}
	if (as3_is(self, &Player_class) || as3_is(self, &Enemy_class)) {
		return 0;
	}
	Number sf = self->scrollFactor->x;
	if (sf > 0 && sf < 1) { /* a parallax layer: the slower it scrolls, the further away */
		return (float)(0.45 + 0.55 * (1 - sf));
	}
	if (as3_is(self, &FlxText_class) || sf == 0) { /* text and HUD in front */
		return -0.45f;
	}
	return 0;
}

/* what the lower screen shows (port/common/PortHooks.c) is not drawn on the top screen as well:
   the score texts (PlayState) and the "X+C TO PLAY" line (MenuState; its buttons: FlxButton.c) */
static bool Mode_hidden(FlxSprite *self)
{
	FlxState *state = Mode_state();
	if (state == NULL) {
		return false;
	}
	if (as3_is(state, &PlayState_class)) {
		PlayState *ps = (PlayState *)state;
		return (void *)self == (void *)ps->_score || (void *)self == (void *)ps->_score2;
	}
	if (as3_is(state, &MenuState_class) && as3_is(self, &FlxText_class)) {
		const char *t = FlxText_get_text((FlxText *)self);
		return t != NULL && strcmp(t, "X+C TO PLAY") == 0;
	}
	return false;
}

/* as2c-base: 49b06e500338 */
void FlxSprite_draw(FlxSprite *self)
{
	if (Mode_hidden(self)) {
		return;
	}
	int32_t was = Stereo_enter(Mode_depth(self));
	FlxSprite_draw__base(self);
	Stereo_leave(was);
}
