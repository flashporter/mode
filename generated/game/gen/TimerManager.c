/* org/flixel/plugin/TimerManager.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT TimerManager_gvt = {
	.FlxBasic_destroy = (void *)TimerManager_destroy,
	.FlxBasic_preUpdate = (void *)FlxBasic_preUpdate,
	.FlxBasic_update = (void *)TimerManager_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxBasic_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
};
static const As3GcRef TimerManager_gcRefs[] = {
	{(uint16_t)offsetof(TimerManager, cameras), 0},
	{(uint16_t)offsetof(TimerManager, _timers), 0},
};
const As3Class TimerManager_class = {
	"TimerManager", &FlxBasic_class, (void *(*)(void))TimerManager_new,
	.gvt = &TimerManager_gvt,
	.gcRefs = TimerManager_gcRefs,
	.gcRefCount = 2,
};

TimerManager *TimerManager_new(void)
{
	TimerManager *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &TimerManager_class;
	TimerManager_ctor(self);
	return self;
}

/**
 * Instantiates a new timer manager.
 */
void TimerManager_ctor(TimerManager *self)
{
	SUPER(FlxBasic_ctor((FlxBasic *)self));
	AS3_STORE_FIELD(As3List *, self, self->_timers, List_new());
	self->visible = false;
	/* don't call draw on this plugin */
}

/**
 * Clean up memory.
 */
void TimerManager_destroy(TimerManager *self)
{
	AS3_SELF(self);
	TimerManager_clear((TimerManager *)self);
	AS3_STORE_FIELD(As3List *, self, self->_timers, NULL);
}

/**
 * Called by <code>FlxG.updatePlugins()</code> before the game state has been updated.
 * Cycles through timers and calls <code>update()</code> on each one.
 */
void TimerManager_update(TimerManager *self)
{
	int32_t i = 0;
	FlxTimer *timer = NULL;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	i = (int32_t)(uint32_t)(((int64_t)(List_length(AS3_NN(As3List *, self->_timers))) - 1));
	while (i >= 0) {
		timer = AS3_AS(any_to_inst((_t1 = self->_timers, _t2 = i--, List_get(_t1, _t2))), FlxTimer);
		if (((((timer != NULL)) && !(AS3_NN(FlxTimer *, timer)->paused)) && !(AS3_NN(FlxTimer *, timer)->finished)) && ((AS3_NN(FlxTimer *, timer)->time_ > 0))) {
			FlxTimer_update((FlxTimer *)timer);
		}
	}
}

/**
 * Add a new timer to the timer manager.
 * Usually called automatically by <code>FlxTimer</code>'s constructor.
 *
 * @param	Timer	The <code>FlxTimer</code> you want to add to the manager.
 */
void TimerManager_add(TimerManager *self, FlxTimer *Timer)
{
	AS3_SELF(self);
	List_push(AS3_NN(As3List *, self->_timers), any_obj(Timer));
}

/**
 * Remove a timer from the timer manager.
 * Usually called automatically by <code>FlxTimer</code>'s <code>stop()</code> function.
 *
 * @param	Timer	The <code>FlxTimer</code> you want to remove from the manager.
 */
void TimerManager_remove(TimerManager *self, FlxTimer *Timer)
{
	int32_t index_ = 0;
	AS3_SELF(self);
	index_ = List_indexOf(AS3_NN(As3List *, self->_timers), any_obj(Timer));
	if (index_ >= 0) {
		List_spliceDrop(AS3_NN(As3List *, self->_timers), index_, 1, NULL);
	}
}

/**
 * Removes all the timers from the timer manager.
 */
void TimerManager_clear(TimerManager *self)
{
	int32_t i = 0;
	FlxTimer *timer = NULL;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	i = (int32_t)(uint32_t)(((int64_t)(List_length(AS3_NN(As3List *, self->_timers))) - 1));
	while (i >= 0) {
		timer = AS3_AS(any_to_inst((_t1 = self->_timers, _t2 = i--, List_get(_t1, _t2))), FlxTimer);
		if (timer != NULL) {
			FlxTimer_destroy((FlxTimer *)timer);
		}
	}
	List_setLength(self->_timers, 0, ANY_UNDEF);
}

void TimerManager_static_init(void)
{
}
