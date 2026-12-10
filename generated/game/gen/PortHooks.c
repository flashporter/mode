/* PortHooks.c (written by tools/port.py: the default per-game hooks, platform/flash/port_hooks.h;
   a game replaces them in port/common, port/3ds or port/pc) */
#include "../game.h"
#include "platform/flash/port_hooks.h"

bool PortHooks_drawBottom(BitmapData *dst)
{
	(void)dst;
	return false; /* the lower screen shows the stage */
}

bool PortHooks_layer(void *object, float *depth)
{
	(void)object, (void)depth;
	return true; /* (asked only when the game's port/ has its own: port_hooks.h) */
}

Any PortHooks_state(void)
{
	/* by the translated C names (port.py port_state_c): no lookup by name, it is asked for each sprite */
	if (FlxG__game == NULL) {
		return ANY_NULL; /* the framework has no state yet (a preloader) */
	}
	return any_obj(FlxG_get_state());
}

/* the game's camera (focus window, button places): port.json "hooks" */
Any PortHooks_camera(void)
{
	static const As3Class *klass;
	static bool looked, has;
	if (!looked) {
		looked = true;
		klass = as3_class_named("FlxG");
		has = klass != NULL && dyn_has(any_class(klass), any_str("camera"));
	}
	return has ? dyn_get(any_class(klass), "camera") : ANY_NULL;
}

/* the game's mouse object (the cursor picture): port.json "hooks" */
Any PortHooks_mouse(void)
{
	static const As3Class *klass;
	static bool looked, has;
	if (!looked) {
		looked = true;
		klass = as3_class_named("FlxG");
		has = klass != NULL && dyn_has(any_class(klass), any_str("mouse"));
	}
	return has ? dyn_get(any_class(klass), "mouse") : ANY_NULL;
}

/* the game's stage width in its own pixels (a button's place): 0 = unknown */
Number PortHooks_stageWidth(void)
{
	static const As3Class *klass;
	static bool looked, has;
	if (!looked) {
		looked = true;
		klass = as3_class_named("FlxG");
		has = klass != NULL && dyn_has(any_class(klass), any_str("width"));
	}
	Any v = has ? dyn_get(any_class(klass), "width") : ANY_UNDEF;
	return v.tag == ANY_T_NUM ? v.u.n : 0;
}

/* the score written in trace.csv: port.json "hooks" */
Number PortHooks_score(void)
{
	static const As3Class *klass;
	static bool looked, has;
	if (!looked) {
		looked = true;
		klass = as3_class_named("FlxG");
		has = klass != NULL && dyn_has(any_class(klass), any_str("score"));
	}
	Any v = has ? dyn_get(any_class(klass), "score") : ANY_UNDEF;
	return v.tag == ANY_T_NUM ? v.u.n : 0;
}
