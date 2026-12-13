/* flash/events/ErrorEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *ErrorEvent_ERROR = "error";

static const GameVT ErrorEvent_gvt = {
	.Event_clone = (void *)ErrorEvent_clone,
};
static const As3GcRef ErrorEvent_gcRefs[] = {
	{(uint16_t)offsetof(ErrorEvent, type), 0},
	{(uint16_t)offsetof(ErrorEvent, target), 1},
	{(uint16_t)offsetof(ErrorEvent, currentTarget), 1},
	{(uint16_t)offsetof(ErrorEvent, text), 0},
};
const As3Class ErrorEvent_class = {
	"ErrorEvent", &TextEvent_class, NULL,
	.gvt = &ErrorEvent_gvt,
	.gcRefs = ErrorEvent_gcRefs,
	.gcRefCount = 4,
};

ErrorEvent *ErrorEvent_new(const char *type, bool bubbles, bool cancelable, const char *text, int32_t id)
{
	ErrorEvent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &ErrorEvent_class;
	Event_fields((Event *)self);
	TextEvent_fields((TextEvent *)self);
	ErrorEvent_fields((ErrorEvent *)self);
	ErrorEvent_ctor(self, type, bubbles, cancelable, text, id);
	return self;
}

void ErrorEvent_ctor(ErrorEvent *self, const char *type, bool bubbles, bool cancelable, const char *text, int32_t id)
{
	SUPER(TextEvent_ctor((TextEvent *)self, type, bubbles, cancelable, text));
	self->_errorID = id;
}

int32_t ErrorEvent_get_errorID(ErrorEvent *self)
{
	AS3_SELF(self);
	return self->_errorID;
	return 0;
}

Event *ErrorEvent_clone(ErrorEvent *self)
{
	AS3_SELF(self);
	return (Event *)ErrorEvent_new(self->type, self->bubbles, self->cancelable, self->text, self->_errorID);
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void ErrorEvent_fields(ErrorEvent *self)
{
}

void ErrorEvent_static_init(void)
{
}
