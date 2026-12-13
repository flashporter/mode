/* org/flixel/FlxState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)FlxGroup_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)FlxState_create,
};
static const As3GcRef FlxState_gcRefs[] = {
	{(uint16_t)offsetof(FlxState, cameras), 0},
	{(uint16_t)offsetof(FlxState, members), 0},
	{(uint16_t)offsetof(FlxState, _sortIndex), 0},
};
const As3Class FlxState_class = {
	"FlxState", &FlxGroup_class, (void *(*)(void))FlxState_new,
	.gvt = &FlxState_gvt,
	.gcRefs = FlxState_gcRefs,
	.gcRefCount = 3,
};

FlxState *FlxState_new(void)
{
	FlxState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxState_class;
	self->length = NAN;
	FlxState_ctor(self);
	return self;
}

/**
 * This is the basic game "state" object - e.g. in a simple game
 * you might have a menu state and a play state.
 * It is for all intents and purpose a fancy FlxGroup.
 * And really, it's not even that fancy.
 *
 * @author	Adam Atomic
 */
void FlxState_ctor(FlxState *self)
{
	SUPER(FlxGroup_ctor((FlxGroup *)self, 0));
}

/**
 * This function is called after the game engine successfully switches states.
 * Override this function, NOT the constructor, to initialize or set up your game state.
 * We do NOT recommend overriding the constructor, unless you want some crazy unpredictable things to happen!
 */
void FlxState_create(FlxState *self)
{
	AS3_SELF(self);
}

void FlxState_static_init(void)
{
}
