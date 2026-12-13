/* flash/events/EventPhase.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

uint32_t EventPhase_CAPTURING_PHASE = 1;
uint32_t EventPhase_AT_TARGET = 2;
uint32_t EventPhase_BUBBLING_PHASE = 3;

const As3Class EventPhase_class = {
	"EventPhase", NULL, (void *(*)(void))EventPhase_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

EventPhase *EventPhase_new(void)
{
	EventPhase *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &EventPhase_class;
	EventPhase_fields((EventPhase *)self);
	EventPhase_ctor(self);
	return self;
}

void EventPhase_ctor(EventPhase *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void EventPhase_fields(EventPhase *self)
{
}

void EventPhase_static_init(void)
{
}
