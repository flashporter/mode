/* escape.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_escape_class = {
	"pkgfn_escape", NULL, (void *(*)(void))pkgfn_escape_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_escape *pkgfn_escape_new(void)
{
	pkgfn_escape *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_escape_class;
	pkgfn_escape_ctor(self);
	return self;
}

void pkgfn_escape_ctor(pkgfn_escape *self)
{
}

const char *pkgfn_escape_call(const char *s)
{
	return URICodec_escape(s);
	return NULL;
}

void pkgfn_escape_static_init(void)
{
}
