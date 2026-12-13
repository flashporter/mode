/* flash/text/AntiAliasType.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *AntiAliasType_ADVANCED = "advanced";
const char *AntiAliasType_NORMAL = "normal";

const As3Class AntiAliasType_class = {
	"AntiAliasType", NULL, (void *(*)(void))AntiAliasType_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

AntiAliasType *AntiAliasType_new(void)
{
	AntiAliasType *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &AntiAliasType_class;
	AntiAliasType_fields((AntiAliasType *)self);
	AntiAliasType_ctor(self);
	return self;
}

void AntiAliasType_ctor(AntiAliasType *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void AntiAliasType_fields(AntiAliasType *self)
{
}

void AntiAliasType_static_init(void)
{
}
