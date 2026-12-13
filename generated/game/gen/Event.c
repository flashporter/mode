/* flash/events/Event.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *Event_ACTIVATE = "activate";
const char *Event_ADDED = "added";
const char *Event_ADDED_TO_STAGE = "addedToStage";
const char *Event_CANCEL = "cancel";
const char *Event_CHANGE = "change";
const char *Event_CLEAR = "clear";
const char *Event_CLOSE = "close";
const char *Event_CLOSING = "closing";
const char *Event_EXITING = "exiting";
const char *Event_NETWORK_CHANGE = "networkChange";
const char *Event_USER_IDLE = "userIdle";
const char *Event_USER_PRESENT = "userPresent";
const char *Event_STANDARD_OUTPUT_CLOSE = "standardOutputClose";
const char *Event_STANDARD_ERROR_CLOSE = "standardErrorClose";
const char *Event_STANDARD_INPUT_CLOSE = "standardInputClose";
const char *Event_COMPLETE = "complete";
const char *Event_CONNECT = "connect";
const char *Event_DEACTIVATE = "deactivate";
const char *Event_ENTER_FRAME = "enterFrame";
const char *Event_EXIT_FRAME = "exitFrame";
const char *Event_FRAME_CONSTRUCTED = "frameConstructed";
const char *Event_FULLSCREEN = "fullScreen";
const char *Event_ID3 = "id3";
const char *Event_INIT = "init";
const char *Event_MOUSE_LEAVE = "mouseLeave";
const char *Event_OPEN = "open";
const char *Event_REMOVED = "removed";
const char *Event_REMOVED_FROM_STAGE = "removedFromStage";
const char *Event_RENDER = "render";
const char *Event_RESIZE = "resize";
const char *Event_SCROLL = "scroll";
const char *Event_SELECT = "select";
const char *Event_SOUND_COMPLETE = "soundComplete";
const char *Event_UNLOAD = "unload";

static const GameVT Event_gvt = {
	.Event_clone = (void *)Event_clone,
};
static const As3GcRef Event_gcRefs[] = {
	{(uint16_t)offsetof(Event, type), 0},
	{(uint16_t)offsetof(Event, target), 1},
	{(uint16_t)offsetof(Event, currentTarget), 1},
};
const As3Class Event_class = {
	"Event", NULL, NULL,
	.gvt = &Event_gvt,
	.gcRefs = Event_gcRefs,
	.gcRefCount = 3,
};

Event *Event_new(const char *type, bool bubbles, bool cancelable)
{
	Event *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Event_class;
	Event_fields((Event *)self);
	Event_ctor(self, type, bubbles, cancelable);
	return self;
}

void Event_ctor(Event *self, const char *type, bool bubbles, bool cancelable)
{
	AS3_STORE_FIELD(const char *, self, self->type, type);
	self->bubbles = bubbles;
	self->cancelable = cancelable;
}

Event *Event_clone(Event *self)
{
	AS3_SELF(self);
	return Event_new(self->type, self->bubbles, self->cancelable);
	return NULL;
}

void Event_preventDefault(Event *self)
{
	AS3_SELF(self);
	if (self->cancelable) {
		self->_defaultPrevented = true;
	}
}

bool Event_isDefaultPrevented(Event *self)
{
	AS3_SELF(self);
	return self->_defaultPrevented;
	return false;
}

void Event_stopPropagation(Event *self)
{
	AS3_SELF(self);
	self->propagationStopped = true;
}

void Event_stopImmediatePropagation(Event *self)
{
	AS3_SELF(self);
	self->propagationStopped = true;
	self->immediateStopped = true;
}

const char *Event_toString(Event *self)
{
	AS3_SELF(self);
	return AS3_CAT("[Event type=\"", self->type, "\" bubbles=", as3_bool_str(self->bubbles), " cancelable=", as3_bool_str(self->cancelable), " eventPhase=", as3_num_str(self->eventPhase), "]");
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Event_fields(Event *self)
{
	self->target = ANY_NULL;
	self->currentTarget = ANY_NULL;
}

void Event_static_init(void)
{
}
