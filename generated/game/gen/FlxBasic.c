/* org/flixel/FlxBasic.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

uint32_t FlxBasic__ACTIVECOUNT;
uint32_t FlxBasic__VISIBLECOUNT;

static const GameVT FlxBasic_gvt = {
	.FlxBasic_destroy = (void *)FlxBasic_destroy,
	.FlxBasic_preUpdate = (void *)FlxBasic_preUpdate,
	.FlxBasic_update = (void *)FlxBasic_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxBasic_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
};
static const As3GcRef FlxBasic_gcRefs[] = {
	{(uint16_t)offsetof(FlxBasic, cameras), 0},
};
const As3Class FlxBasic_class = {
	"FlxBasic", NULL, (void *(*)(void))FlxBasic_new,
	.gvt = &FlxBasic_gvt,
	.gcRefs = FlxBasic_gcRefs,
	.gcRefCount = 1,
};

FlxBasic *FlxBasic_new(void)
{
	FlxBasic *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxBasic_class;
	FlxBasic_ctor(self);
	return self;
}

/**
 * Instantiate the basic flixel object.
 */
void FlxBasic_ctor(FlxBasic *self)
{
	self->ID = (-1);
	self->exists = true;
	self->active = true;
	self->visible = true;
	self->alive = true;
	self->ignoreDrawDebug = false;
}

/**
 * Override this function to null out variables or manually call
 * <code>destroy()</code> on class members if necessary.
 * Don't forget to call <code>super.destroy()</code>!
 */
void FlxBasic_destroy(FlxBasic *self)
{
	AS3_SELF(self);
}

/**
 * Pre-update is called right before <code>update()</code> on each object in the game loop.
 */
void FlxBasic_preUpdate(FlxBasic *self)
{
	AS3_SELF(self);
	FlxBasic__ACTIVECOUNT++;
}

/**
 * Override this function to update your class's position and appearance.
 * This is where most of your game rules and behavioral code will go.
 */
void FlxBasic_update(FlxBasic *self)
{
	AS3_SELF(self);
}

/**
 * Post-update is called right after <code>update()</code> on each object in the game loop.
 */
void FlxBasic_postUpdate(FlxBasic *self)
{
	AS3_SELF(self);
}

/**
 * Override this function to control how the object is drawn.
 * Overriding <code>draw()</code> is rarely necessary, but can be very useful.
 */
void FlxBasic_draw(FlxBasic *self)
{
	FlxCamera *camera = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if (self->cameras == NULL) {
		AS3_STORE_FIELD(As3List *, self, self->cameras, FlxG_cameras);
	}
	i = 0;
	l = AS3_NN(As3List *, self->cameras)->length;
	while (i < l) {
		camera = AS3_ITEM_TO(FlxCamera *, (_t1 = self->cameras, _t2 = i++, List_get(_t1, (int32_t)(_t2))), (_t1 = self->cameras, _t2 = i++, List_getObj(_t1, (int32_t)(_t2))), &FlxCamera_class);
		FlxBasic__VISIBLECOUNT++;
		if (FlxG_visualDebug && !self->ignoreDrawDebug) {
			V_FlxBasic_drawDebug(self, camera);
		}
	}
}

/**
 * Override this function to draw custom "debug mode" graphics to the
 * specified camera while the debugger's visual mode is toggled on.
 *
 * @param	Camera	Which camera to draw the debug visuals to.
 */
void FlxBasic_drawDebug(FlxBasic *self, FlxCamera *Camera)
{
	AS3_SELF(self);
}

/**
 * Handy function for "killing" game objects.
 * Default behavior is to flag them as nonexistent AND dead.
 * However, if you want the "corpse" to remain in the game,
 * like to animate an effect or whatever, you should override this,
 * setting only alive to false, and leaving exists true.
 */
void FlxBasic_kill(FlxBasic *self)
{
	AS3_SELF(self);
	self->alive = false;
	self->exists = false;
}

/**
 * Handy function for bringing game objects "back to life". Just sets alive and exists back to true.
 * In practice, this function is most often called by <code>FlxObject.reset()</code>.
 */
void FlxBasic_revive(FlxBasic *self)
{
	AS3_SELF(self);
	self->alive = true;
	self->exists = true;
}

/**
 * Convert object to readable string name.  Useful for debugging, save games, etc.
 */
const char *FlxBasic_toString(FlxBasic *self)
{
	AS3_SELF(self);
	return FlxU_getClassName(any_obj(self), true);
	return NULL;
}

void FlxBasic_static_init(void)
{
}
