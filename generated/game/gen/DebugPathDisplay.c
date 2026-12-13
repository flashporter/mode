/* org/flixel/plugin/DebugPathDisplay.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT DebugPathDisplay_gvt = {
	.FlxBasic_destroy = (void *)DebugPathDisplay_destroy,
	.FlxBasic_preUpdate = (void *)FlxBasic_preUpdate,
	.FlxBasic_update = (void *)FlxBasic_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)DebugPathDisplay_draw,
	.FlxBasic_drawDebug = (void *)DebugPathDisplay_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
};
static const As3GcRef DebugPathDisplay_gcRefs[] = {
	{(uint16_t)offsetof(DebugPathDisplay, cameras), 0},
	{(uint16_t)offsetof(DebugPathDisplay, _paths), 0},
};
const As3Class DebugPathDisplay_class = {
	"DebugPathDisplay", &FlxBasic_class, (void *(*)(void))DebugPathDisplay_new,
	.gvt = &DebugPathDisplay_gvt,
	.gcRefs = DebugPathDisplay_gcRefs,
	.gcRefCount = 2,
};

DebugPathDisplay *DebugPathDisplay_new(void)
{
	DebugPathDisplay *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &DebugPathDisplay_class;
	DebugPathDisplay_ctor(self);
	return self;
}

/**
 * Instantiates a new debug path display manager.
 */
void DebugPathDisplay_ctor(DebugPathDisplay *self)
{
	SUPER(FlxBasic_ctor((FlxBasic *)self));
	AS3_STORE_FIELD(As3List *, self, self->_paths, List_new());
	self->active = false;
	/* don't call update on this plugin */
}

/**
 * Clean up memory.
 */
void DebugPathDisplay_destroy(DebugPathDisplay *self)
{
	AS3_SELF(self);
	SUPER(FlxBasic_destroy((FlxBasic *)self));
	DebugPathDisplay_clear((DebugPathDisplay *)self);
	AS3_STORE_FIELD(As3List *, self, self->_paths, NULL);
}

/**
 * Called by <code>FlxG.drawPlugins()</code> after the game state has been drawn.
 * Cycles through cameras and calls <code>drawDebug()</code> on each one.
 */
void DebugPathDisplay_draw(DebugPathDisplay *self)
{
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if (!FlxG_visualDebug || self->ignoreDrawDebug) {
		return;
	}
	if (self->cameras == NULL) {
		AS3_STORE_FIELD(As3List *, self, self->cameras, FlxG_cameras);
	}
	i = 0;
	l = AS3_NN(As3List *, self->cameras)->length;
	while (i < l) {
		V_FlxBasic_drawDebug(self, AS3_ITEM_TO(FlxCamera *, (_t1 = self->cameras, _t2 = i++, List_get(_t1, (int32_t)(_t2))), (_t1 = self->cameras, _t2 = i++, List_getObj(_t1, (int32_t)(_t2))), &FlxCamera_class));
	}
}

/**
 * Similar to <code>FlxObject</code>'s <code>drawDebug()</code> functionality,
 * this function calls <code>drawDebug()</code> on each <code>FlxPath</code> for the specified camera.
 * Very helpful for debugging!
 *
 * @param	Camera	Which <code>FlxCamera</code> object to draw the debug data to.
 */
void DebugPathDisplay_drawDebug(DebugPathDisplay *self, FlxCamera *Camera)
{
	int32_t i = 0;
	FlxPath *path = NULL;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	i = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, self->_paths)->length) - 1));
	while (i >= 0) {
		path = AS3_AS(any_to_inst((_t1 = self->_paths, _t2 = i--, List_get(_t1, _t2))), FlxPath);
		if (((path != NULL)) && !(AS3_NN(FlxPath *, path)->ignoreDrawDebug)) {
			FlxPath_drawDebug((FlxPath *)path, Camera);
		}
	}
}

/**
 * Add a path to the path debug display manager.
 * Usually called automatically by <code>FlxPath</code>'s constructor.
 *
 * @param	Path	The <code>FlxPath</code> you want to add to the manager.
 */
void DebugPathDisplay_add(DebugPathDisplay *self, FlxPath *Path)
{
	AS3_SELF(self);
	List_push(AS3_NN(As3List *, self->_paths), any_obj(Path));
}

/**
 * Remove a path from the path debug display manager.
 * Usually called automatically by <code>FlxPath</code>'s <code>destroy()</code> function.
 *
 * @param	Path	The <code>FlxPath</code> you want to remove from the manager.
 */
void DebugPathDisplay_remove(DebugPathDisplay *self, FlxPath *Path)
{
	int32_t index_ = 0;
	AS3_SELF(self);
	index_ = List_indexOf(AS3_NN(As3List *, self->_paths), any_obj(Path));
	if (index_ >= 0) {
		List_spliceDrop(AS3_NN(As3List *, self->_paths), index_, 1, NULL);
	}
}

/**
 * Removes all the paths from the path debug display manager.
 */
void DebugPathDisplay_clear(DebugPathDisplay *self)
{
	int32_t i = 0;
	FlxPath *path = NULL;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	i = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, self->_paths)->length) - 1));
	while (i >= 0) {
		path = AS3_AS(any_to_inst((_t1 = self->_paths, _t2 = i--, List_get(_t1, _t2))), FlxPath);
		if (path != NULL) {
			FlxPath_destroy((FlxPath *)path);
		}
	}
	List_setLength(self->_paths, 0, ANY_UNDEF);
}

void DebugPathDisplay_static_init(void)
{
}
