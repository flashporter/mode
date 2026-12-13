/* flash/events/TextEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *TextEvent_LINK = "link";
const char *TextEvent_TEXT_INPUT = "textInput";

static const GameVT TextEvent_gvt = {
	.Event_clone = (void *)TextEvent_clone,
};
static const As3GcRef TextEvent_gcRefs[] = {
	{(uint16_t)offsetof(TextEvent, type), 0},
	{(uint16_t)offsetof(TextEvent, target), 1},
	{(uint16_t)offsetof(TextEvent, currentTarget), 1},
	{(uint16_t)offsetof(TextEvent, text), 0},
};
const As3Class TextEvent_class = {
	"TextEvent", &Event_class, NULL,
	.gvt = &TextEvent_gvt,
	.gcRefs = TextEvent_gcRefs,
	.gcRefCount = 4,
};

TextEvent *TextEvent_new(const char *type, bool bubbles, bool cancelable, const char *text)
{
	TextEvent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &TextEvent_class;
	Event_fields((Event *)self);
	TextEvent_fields((TextEvent *)self);
	TextEvent_ctor(self, type, bubbles, cancelable, text);
	return self;
}

void TextEvent_ctor(TextEvent *self, const char *type, bool bubbles, bool cancelable, const char *text)
{
	SUPER(Event_ctor((Event *)self, type, bubbles, cancelable));
	AS3_STORE_FIELD(const char *, self, self->text, text);
}

Event *TextEvent_clone(TextEvent *self)
{
	AS3_SELF(self);
	return (Event *)TextEvent_new(self->type, self->bubbles, self->cancelable, self->text);
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TextEvent_fields(TextEvent *self)
{
}

void TextEvent_static_init(void)
{
}
