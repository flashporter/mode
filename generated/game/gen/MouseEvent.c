/* flash/events/MouseEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *MouseEvent_CLICK = "click";
const char *MouseEvent_DOUBLE_CLICK = "doubleClick";
const char *MouseEvent_MOUSE_DOWN = "mouseDown";
const char *MouseEvent_MOUSE_MOVE = "mouseMove";
const char *MouseEvent_MOUSE_OUT = "mouseOut";
const char *MouseEvent_MOUSE_OVER = "mouseOver";
const char *MouseEvent_MOUSE_UP = "mouseUp";
const char *MouseEvent_MOUSE_WHEEL = "mouseWheel";
const char *MouseEvent_ROLL_OUT = "rollOut";
const char *MouseEvent_ROLL_OVER = "rollOver";

static const GameVT MouseEvent_gvt = {
	.Event_clone = (void *)MouseEvent_clone,
};
static const As3GcRef MouseEvent_gcRefs[] = {
	{(uint16_t)offsetof(MouseEvent, type), 0},
	{(uint16_t)offsetof(MouseEvent, target), 1},
	{(uint16_t)offsetof(MouseEvent, currentTarget), 1},
	{(uint16_t)offsetof(MouseEvent, relatedObject), 1},
};
const As3Class MouseEvent_class = {
	"MouseEvent", &Event_class, NULL,
	.gvt = &MouseEvent_gvt,
	.gcRefs = MouseEvent_gcRefs,
	.gcRefCount = 4,
};

MouseEvent *MouseEvent_new(const char *type, bool bubbles, bool cancelable, Number localX, Number localY, Any relatedObject, bool ctrlKey, bool altKey, bool shiftKey, bool buttonDown, int32_t delta)
{
	MouseEvent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MouseEvent_class;
	Event_fields((Event *)self);
	MouseEvent_fields((MouseEvent *)self);
	MouseEvent_ctor(self, type, bubbles, cancelable, localX, localY, relatedObject, ctrlKey, altKey, shiftKey, buttonDown, delta);
	return self;
}

void MouseEvent_ctor(MouseEvent *self, const char *type, bool bubbles, bool cancelable, Number localX, Number localY, Any relatedObject, bool ctrlKey, bool altKey, bool shiftKey, bool buttonDown, int32_t delta)
{
	SUPER(Event_ctor((Event *)self, type, bubbles, cancelable));
	self->localX = localX;
	self->localY = localY;
	AS3_STORE_WB_ANY(self->relatedObject, relatedObject);
	self->ctrlKey = ctrlKey;
	self->altKey = altKey;
	self->shiftKey = shiftKey;
	self->buttonDown = buttonDown;
	self->delta = delta;
}

/* ADAPTATION: Flash redraws the screen now; the port draws every frame anyway */
void MouseEvent_updateAfterEvent(MouseEvent *self)
{
	AS3_SELF(self);
}

Event *MouseEvent_clone(MouseEvent *self)
{
	MouseEvent *e = NULL;
	AS3_SELF(self);
	e = MouseEvent_new(self->type, self->bubbles, self->cancelable, self->localX, self->localY, self->relatedObject, self->ctrlKey, self->altKey, self->shiftKey, self->buttonDown, self->delta);
	AS3_NN(MouseEvent *, e)->stageX = self->stageX;
	AS3_NN(MouseEvent *, e)->stageY = self->stageY;
	return (Event *)e;
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void MouseEvent_fields(MouseEvent *self)
{
	self->localX = NAN;
	self->localY = NAN;
	self->stageX = NAN;
	self->stageY = NAN;
	self->relatedObject = ANY_NULL;
}

void MouseEvent_static_init(void)
{
}
