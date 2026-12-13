/* flash/events/IOErrorEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *IOErrorEvent_IO_ERROR = "ioError";
const char *IOErrorEvent_STANDARD_OUTPUT_IO_ERROR = "standardOutputIoError";
const char *IOErrorEvent_STANDARD_ERROR_IO_ERROR = "standardErrorIoError";
const char *IOErrorEvent_STANDARD_INPUT_IO_ERROR = "standardInputIoError";

static const GameVT IOErrorEvent_gvt = {
	.Event_clone = (void *)IOErrorEvent_clone,
};
static const As3GcRef IOErrorEvent_gcRefs[] = {
	{(uint16_t)offsetof(IOErrorEvent, type), 0},
	{(uint16_t)offsetof(IOErrorEvent, target), 1},
	{(uint16_t)offsetof(IOErrorEvent, currentTarget), 1},
	{(uint16_t)offsetof(IOErrorEvent, text), 0},
};
const As3Class IOErrorEvent_class = {
	"IOErrorEvent", &ErrorEvent_class, NULL,
	.gvt = &IOErrorEvent_gvt,
	.gcRefs = IOErrorEvent_gcRefs,
	.gcRefCount = 4,
};

IOErrorEvent *IOErrorEvent_new(const char *type, bool bubbles, bool cancelable, const char *text, int32_t id)
{
	IOErrorEvent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &IOErrorEvent_class;
	Event_fields((Event *)self);
	TextEvent_fields((TextEvent *)self);
	ErrorEvent_fields((ErrorEvent *)self);
	IOErrorEvent_fields((IOErrorEvent *)self);
	IOErrorEvent_ctor(self, type, bubbles, cancelable, text, id);
	return self;
}

void IOErrorEvent_ctor(IOErrorEvent *self, const char *type, bool bubbles, bool cancelable, const char *text, int32_t id)
{
	SUPER(ErrorEvent_ctor((ErrorEvent *)self, type, bubbles, cancelable, text, id));
}

Event *IOErrorEvent_clone(IOErrorEvent *self)
{
	AS3_SELF(self);
	return (Event *)IOErrorEvent_new(self->type, self->bubbles, self->cancelable, self->text, ErrorEvent_get_errorID((ErrorEvent *)self));
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void IOErrorEvent_fields(IOErrorEvent *self)
{
}

void IOErrorEvent_static_init(void)
{
}
