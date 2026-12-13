/* SoftKeyboard.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

Any SoftKeyboard_answer = {.tag = ANY_T_NULL};

const As3Class SoftKeyboard_class = {
	"SoftKeyboard", NULL, (void *(*)(void))SoftKeyboard_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

SoftKeyboard *SoftKeyboard_new(void)
{
	SoftKeyboard *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SoftKeyboard_class;
	SoftKeyboard_fields((SoftKeyboard *)self);
	SoftKeyboard_ctor(self);
	return self;
}

void SoftKeyboard_ctor(SoftKeyboard *self)
{
}

const char *SoftKeyboard_ask(const char *initial, int32_t maxChars, const char *restrict_)
{
	if (!any_is_null(SoftKeyboard_answer)) {
		return any_coerce_str(any_callv(SoftKeyboard_answer, 3, (Any[]){any_str(initial), any_num(maxChars), any_str(restrict_)}));
	}
	return NativeKeyboard_open(initial, maxChars, restrict_);
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SoftKeyboard_fields(SoftKeyboard *self)
{
}

void SoftKeyboard_static_init(void)
{
}
