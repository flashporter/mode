/* org/flixel/FlxTimer.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef FlxTimer_gcRefs[] = {
	{(uint16_t)offsetof(FlxTimer, _callback), 1},
};
const As3Class FlxTimer_class = {
	"FlxTimer", NULL, (void *(*)(void))FlxTimer_new,
	.gcRefs = FlxTimer_gcRefs,
	.gcRefCount = 1,
};

FlxTimer *FlxTimer_new(void)
{
	FlxTimer *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxTimer_class;
	self->time_ = NAN;
	AS3_STORE_WB_ANY(self->_callback, ANY_NULL);
	self->_timeCounter = NAN;
	FlxTimer_ctor(self);
	return self;
}

/**
 * Instantiate the timer.  Does not set or start the timer.
 */
void FlxTimer_ctor(FlxTimer *self)
{
	self->time_ = 0;
	self->loops = 0;
	AS3_STORE_WB_ANY(self->_callback, any_obj(NULL));
	self->_timeCounter = 0;
	self->_loopsCounter = 0;
	self->paused = false;
	self->finished = false;
}

/**
 * Clean up memory.
 */
void FlxTimer_destroy(FlxTimer *self)
{
	AS3_SELF(self);
	FlxTimer_stop((FlxTimer *)self);
	AS3_STORE_WB_ANY(self->_callback, any_obj(NULL));
}

/**
 * Called by the timer manager plugin to update the timer.
 * If time runs out, the loop counter is advanced, the timer reset, and the callback called if it exists.
 * If the timer runs out of loops, then the timer calls <code>stop()</code>.
 * However, callbacks are called AFTER <code>stop()</code> is called.
 */
void FlxTimer_update(FlxTimer *self)
{
	AS3_SELF(self);
	self->_timeCounter += FlxG_elapsed;
	while ((((self->_timeCounter >= self->time_)) && !self->paused) && !self->finished) {
		self->_timeCounter -= self->time_;
		self->_loopsCounter++;
		if ((((int64_t)self->loops > (int64_t)0)) && ((self->_loopsCounter >= self->loops))) {
			FlxTimer_stop((FlxTimer *)self);
		}
		if (!any_is_null(self->_callback)) {
			any_callv(self->_callback, 1, (Any[]){any_obj(self)});
		}
	}
}

/**
 * Starts or resumes the timer.  If this timer was paused,
 * then all the parameters are ignored, and the timer is resumed.
 * Adds the timer to the timer manager.
 *
 * @param	Time		How many seconds it takes for the timer to go off.
 * @param	Loops		How many times the timer should go off.  Default is 1, or "just count down once."
 * @param	Callback	Optional, triggered whenever the time runs out, once for each loop.  Callback should be formed "onTimer(Timer:FlxTimer);"
 *
 * @return	A reference to itself (handy for chaining or whatever).
 */
FlxTimer *FlxTimer_start(FlxTimer *self, Number Time, uint32_t Loops, Any Callback)
{
	TimerManager *timerManager = NULL;
	AS3_SELF(self);
	timerManager = FlxTimer_get_manager();
	if (timerManager != NULL) {
		TimerManager_add((TimerManager *)timerManager, self);
	}
	if (self->paused) {
		self->paused = false;
		return self;
	}
	self->paused = false;
	self->finished = false;
	self->time_ = Time;
	self->loops = Loops;
	AS3_STORE_WB_ANY(self->_callback, Callback);
	self->_timeCounter = 0;
	self->_loopsCounter = 0;
	return self;
	return NULL;
}

/**
 * Stops the timer and removes it from the timer manager.
 */
void FlxTimer_stop(FlxTimer *self)
{
	TimerManager *timerManager = NULL;
	AS3_SELF(self);
	self->finished = true;
	timerManager = FlxTimer_get_manager();
	if (timerManager != NULL) {
		TimerManager_remove((TimerManager *)timerManager, self);
	}
}

/**
 * Read-only: check how much time is left on the timer.
 */
Number FlxTimer_get_timeLeft(FlxTimer *self)
{
	AS3_SELF(self);
	return (self->time_ - self->_timeCounter);
	return NAN;
}

/**
 * Read-only: check how many loops are left on the timer.
 */
int32_t FlxTimer_get_loopsLeft(FlxTimer *self)
{
	AS3_SELF(self);
	return (int32_t)(uint32_t)(((int64_t)self->loops - self->_loopsCounter));
	return 0;
}

/**
 * Read-only: how far along the timer is, on a scale of 0.0 to 1.0.
 */
Number FlxTimer_get_progress(FlxTimer *self)
{
	AS3_SELF(self);
	if (self->time_ > 0) {
		return ((Number)self->_timeCounter / self->time_);
	} else {
		return 0;
	}
	return NAN;
}

TimerManager *FlxTimer_get_manager(void)
{
	return AS3_AS((void *)FlxG_getPlugin(&TimerManager_class), TimerManager);
	return NULL;
}

void FlxTimer_static_init(void)
{
}
