/* flash/events/SampleDataEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *SampleDataEvent_SAMPLE_DATA = "sampleData";

static const GameVT SampleDataEvent_gvt = {
	.Event_clone = (void *)SampleDataEvent_clone,
};
static const As3GcRef SampleDataEvent_gcRefs[] = {
	{(uint16_t)offsetof(SampleDataEvent, type), 0},
	{(uint16_t)offsetof(SampleDataEvent, target), 1},
	{(uint16_t)offsetof(SampleDataEvent, currentTarget), 1},
	{(uint16_t)offsetof(SampleDataEvent, data), 0},
};
const As3Class SampleDataEvent_class = {
	"SampleDataEvent", &Event_class, NULL,
	.gvt = &SampleDataEvent_gvt,
	.gcRefs = SampleDataEvent_gcRefs,
	.gcRefCount = 4,
};

SampleDataEvent *SampleDataEvent_new(const char *type, bool bubbles, bool cancelable, Number theposition, As3Bytes *thedata)
{
	SampleDataEvent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SampleDataEvent_class;
	Event_fields((Event *)self);
	SampleDataEvent_fields((SampleDataEvent *)self);
	SampleDataEvent_ctor(self, type, bubbles, cancelable, theposition, thedata);
	return self;
}

void SampleDataEvent_ctor(SampleDataEvent *self, const char *type, bool bubbles, bool cancelable, Number theposition, As3Bytes *thedata)
{
	SUPER(Event_ctor((Event *)self, type, bubbles, cancelable));
	self->position = theposition;
	AS3_STORE_FIELD(As3Bytes *, self, self->data, thedata);
}

Event *SampleDataEvent_clone(SampleDataEvent *self)
{
	AS3_SELF(self);
	return (Event *)SampleDataEvent_new(self->type, self->bubbles, self->cancelable, self->position, self->data);
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SampleDataEvent_fields(SampleDataEvent *self)
{
	self->position = NAN;
}

void SampleDataEvent_static_init(void)
{
}
