/* flash/utils/Timer.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Timer_gvt = {
	.EventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.EventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.EventDispatcher_eventParent = (void *)EventDispatcher_eventParent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef Timer_gcRefs[] = {
	{(uint16_t)offsetof(Timer, _listeners), 1},
	{(uint16_t)offsetof(Timer, _dispatchTarget), 1},
};
const As3Class Timer_class = {
	"Timer", &EventDispatcher_class, NULL,
	.gvt = &Timer_gvt,
	.gcRefs = Timer_gcRefs,
	.gcRefCount = 2,
};

Timer *Timer_new(Number delay, int32_t repeatCount)
{
	if (!Timer_inited)
		Timer_static_init();
	Timer *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Timer_class;
	EventDispatcher_fields((EventDispatcher *)self);
	Timer_fields((Timer *)self);
	Timer_ctor(self, delay, repeatCount);
	return self;
}

void Timer_ctor(Timer *self, Number delay, int32_t repeatCount)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
	if ((delay < 0) || !(isfinite((Number)delay))) {
		as3_throw(any_obj(RangeError_new("Error #2066: The Timer delay specified is out of range.", 2066)));
	}
	self->_delay = delay;
	self->_repeatCount = repeatCount;
}

Number Timer_get_delay(Timer *self)
{
	AS3_SELF(self);
	return self->_delay;
	return NAN;
}

void Timer_set_delay(Timer *self, Number value)
{
	AS3_SELF(self);
	if ((value < 0) || !(isfinite((Number)value))) {
		as3_throw(any_obj(RangeError_new("Error #2066: The Timer delay specified is out of range.", 2066)));
	}
	self->_delay = value;
	if (Timer_get_running(self)) {
		Timer_stop((Timer *)self);
		Timer_start((Timer *)self);
	}
}

int32_t Timer_get_repeatCount(Timer *self)
{
	AS3_SELF(self);
	return self->_repeatCount;
	return 0;
}

void Timer_set_repeatCount(Timer *self, int32_t value)
{
	AS3_SELF(self);
	self->_repeatCount = value;
	if ((Timer_get_running(self) && (self->_repeatCount > 0)) && (self->_currentCount >= self->_repeatCount)) {
		Timer_stop((Timer *)self);
	}
}

int32_t Timer_get_currentCount(Timer *self)
{
	AS3_SELF(self);
	return self->_currentCount;
	return 0;
}

bool Timer_get_running(Timer *self)
{
	AS3_SELF(self);
	return ((int64_t)self->_id != (int64_t)0);
	return false;
}

void Timer_start(Timer *self)
{
	AS3_SELF(self);
	if ((int64_t)self->_id == (int64_t)0) {
		self->_id = ((TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_add(any_fn(self, (void *)Timer_fire), self->_delay, List_new(), true));
	}
}

void Timer_stop(Timer *self)
{
	AS3_SELF(self);
	if ((int64_t)self->_id != (int64_t)0) {
		(TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_remove(self->_id);
		self->_id = 0;
	}
}

void Timer_reset(Timer *self)
{
	AS3_SELF(self);
	Timer_stop((Timer *)self);
	self->_currentCount = 0;
}

void Timer_fire(Timer *self)
{
	AS3_SELF(self);
	/* the TIMER listeners first, then the count is compared: a listener that raises repeatCount gets */
	/* another tick, one that stops the timer gets no TIMER_COMPLETE (audit OT-04, 2026-11-25; the */
	/* order of Ruffle's Timer, which follows Flash Player) */
	self->_currentCount++;
	EventDispatcher_dispatchEvent((EventDispatcher *)self, (Event *)TimerEvent_new(TimerEvent_TIMER, false, false));
	if ((((int64_t)self->_id != (int64_t)0) && (self->_repeatCount > 0)) && (self->_currentCount >= self->_repeatCount)) {
		Timer_stop((Timer *)self);
		EventDispatcher_dispatchEvent((EventDispatcher *)self, (Event *)TimerEvent_new(TimerEvent_TIMER_COMPLETE, false, false));
	}
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Timer_fields(Timer *self)
{
	self->_delay = NAN;
	self->_currentCount = 0;
	self->_id = 0;
}

bool Timer_inited;
void Timer_static_init(void)
{
	if (Timer_inited)
		return;
	Timer_inited = true;
	EventDispatcher_static_init();
}
