/* flash/text/TextLineMetrics.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class TextLineMetrics_class = {
	"TextLineMetrics", NULL, NULL,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

TextLineMetrics *TextLineMetrics_new(Number x, Number width, Number height, Number ascent, Number descent, Number leading)
{
	TextLineMetrics *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &TextLineMetrics_class;
	TextLineMetrics_fields((TextLineMetrics *)self);
	TextLineMetrics_ctor(self, x, width, height, ascent, descent, leading);
	return self;
}

void TextLineMetrics_ctor(TextLineMetrics *self, Number x, Number width, Number height, Number ascent, Number descent, Number leading)
{
	self->x = x;
	self->width = width;
	self->height = height;
	self->ascent = ascent;
	self->descent = descent;
	self->leading = leading;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TextLineMetrics_fields(TextLineMetrics *self)
{
	self->x = NAN;
	self->width = NAN;
	self->height = NAN;
	self->ascent = NAN;
	self->descent = NAN;
	self->leading = NAN;
}

void TextLineMetrics_static_init(void)
{
}
