/* flash/text/TextFieldType.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *TextFieldType_DYNAMIC = "dynamic";
const char *TextFieldType_INPUT = "input";

const As3Class TextFieldType_class = {
	"TextFieldType", NULL, (void *(*)(void))TextFieldType_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

TextFieldType *TextFieldType_new(void)
{
	TextFieldType *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &TextFieldType_class;
	TextFieldType_fields((TextFieldType *)self);
	TextFieldType_ctor(self);
	return self;
}

void TextFieldType_ctor(TextFieldType *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TextFieldType_fields(TextFieldType *self)
{
}

void TextFieldType_static_init(void)
{
}
