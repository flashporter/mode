/* flash/events/KeyboardEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *KeyboardEvent_KEY_DOWN = "keyDown";
const char *KeyboardEvent_KEY_UP = "keyUp";

static const GameVT KeyboardEvent_gvt = {
	.Event_clone = (void *)KeyboardEvent_clone,
};
static const As3GcRef KeyboardEvent_gcRefs[] = {
	{(uint16_t)offsetof(KeyboardEvent, type), 0},
	{(uint16_t)offsetof(KeyboardEvent, target), 1},
	{(uint16_t)offsetof(KeyboardEvent, currentTarget), 1},
};
const As3Class KeyboardEvent_class = {
	"KeyboardEvent", &Event_class, NULL,
	.gvt = &KeyboardEvent_gvt,
	.gcRefs = KeyboardEvent_gcRefs,
	.gcRefCount = 3,
};

KeyboardEvent *KeyboardEvent_new(const char *type, bool bubbles, bool cancelable, uint32_t charCodeValue, uint32_t keyCodeValue, uint32_t keyLocationValue, bool ctrlKeyValue, bool altKeyValue, bool shiftKeyValue)
{
	KeyboardEvent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &KeyboardEvent_class;
	Event_fields((Event *)self);
	KeyboardEvent_fields((KeyboardEvent *)self);
	KeyboardEvent_ctor(self, type, bubbles, cancelable, charCodeValue, keyCodeValue, keyLocationValue, ctrlKeyValue, altKeyValue, shiftKeyValue);
	return self;
}

void KeyboardEvent_ctor(KeyboardEvent *self, const char *type, bool bubbles, bool cancelable, uint32_t charCodeValue, uint32_t keyCodeValue, uint32_t keyLocationValue, bool ctrlKeyValue, bool altKeyValue, bool shiftKeyValue)
{
	SUPER(Event_ctor((Event *)self, type, bubbles, cancelable));
	self->charCode = charCodeValue;
	self->keyCode = keyCodeValue;
	self->keyLocation = keyLocationValue;
	self->ctrlKey = ctrlKeyValue;
	self->altKey = altKeyValue;
	self->shiftKey = shiftKeyValue;
}

/* ADAPTATION: Flash redraws the screen now; the port draws every frame anyway */
void KeyboardEvent_updateAfterEvent(KeyboardEvent *self)
{
	AS3_SELF(self);
}

Event *KeyboardEvent_clone(KeyboardEvent *self)
{
	AS3_SELF(self);
	return (Event *)KeyboardEvent_new(self->type, self->bubbles, self->cancelable, self->charCode, self->keyCode, self->keyLocation, self->ctrlKey, self->altKey, self->shiftKey);
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void KeyboardEvent_fields(KeyboardEvent *self)
{
}

void KeyboardEvent_static_init(void)
{
}
