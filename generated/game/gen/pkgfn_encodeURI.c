/* encodeURI.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_encodeURI_class = {
	"pkgfn_encodeURI", NULL, (void *(*)(void))pkgfn_encodeURI_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_encodeURI *pkgfn_encodeURI_new(void)
{
	pkgfn_encodeURI *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_encodeURI_class;
	pkgfn_encodeURI_ctor(self);
	return self;
}

void pkgfn_encodeURI_ctor(pkgfn_encodeURI *self)
{
}

const char *pkgfn_encodeURI_call(const char *uri)
{
	return URICodec_encode(uri, "-_.!~*'();/?:@&=+$,#");
	return NULL;
}

void pkgfn_encodeURI_static_init(void)
{
}
