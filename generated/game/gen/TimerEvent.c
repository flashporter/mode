/* flash/events/TimerEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *TimerEvent_TIMER = "timer";
const char *TimerEvent_TIMER_COMPLETE = "timerComplete";

static const GameVT TimerEvent_gvt = {
	.Event_clone = (void *)TimerEvent_clone,
};
static const As3GcRef TimerEvent_gcRefs[] = {
	{(uint16_t)offsetof(TimerEvent, type), 0},
	{(uint16_t)offsetof(TimerEvent, target), 1},
	{(uint16_t)offsetof(TimerEvent, currentTarget), 1},
};
const As3Class TimerEvent_class = {
	"TimerEvent", &Event_class, NULL,
	.gvt = &TimerEvent_gvt,
	.gcRefs = TimerEvent_gcRefs,
	.gcRefCount = 3,
};

TimerEvent *TimerEvent_new(const char *type, bool bubbles, bool cancelable)
{
	TimerEvent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &TimerEvent_class;
	Event_fields((Event *)self);
	TimerEvent_fields((TimerEvent *)self);
	TimerEvent_ctor(self, type, bubbles, cancelable);
	return self;
}

void TimerEvent_ctor(TimerEvent *self, const char *type, bool bubbles, bool cancelable)
{
	SUPER(Event_ctor((Event *)self, type, bubbles, cancelable));
}

/* ADAPTATION: Flash redraws the screen now; the port draws every frame anyway */
void TimerEvent_updateAfterEvent(TimerEvent *self)
{
	AS3_SELF(self);
}

Event *TimerEvent_clone(TimerEvent *self)
{
	AS3_SELF(self);
	return (Event *)TimerEvent_new(self->type, self->bubbles, self->cancelable);
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TimerEvent_fields(TimerEvent *self)
{
}

void TimerEvent_static_init(void)
{
}
