/* unescape.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_unescape_class = {
	"pkgfn_unescape", NULL, (void *(*)(void))pkgfn_unescape_new,
};

pkgfn_unescape *pkgfn_unescape_new(void)
{
	pkgfn_unescape *self = as3_alloc_obj(sizeof *self);
	self->klass = &pkgfn_unescape_class;
	pkgfn_unescape_ctor(self);
	return self;
}

void pkgfn_unescape_ctor(pkgfn_unescape *self)
{
}

const char *pkgfn_unescape_call(const char *s)
{
	return URICodec_unescape(s);
	return NULL;
}

void pkgfn_unescape_static_init(void)
{
}
