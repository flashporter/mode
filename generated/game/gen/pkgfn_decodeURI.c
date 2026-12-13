/* decodeURI.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_decodeURI_class = {
	"pkgfn_decodeURI", NULL, (void *(*)(void))pkgfn_decodeURI_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_decodeURI *pkgfn_decodeURI_new(void)
{
	pkgfn_decodeURI *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_decodeURI_class;
	pkgfn_decodeURI_ctor(self);
	return self;
}

void pkgfn_decodeURI_ctor(pkgfn_decodeURI *self)
{
}

const char *pkgfn_decodeURI_call(const char *uri)
{
	return URICodec_decode(uri, ";/?:@&=+$,#");
	return NULL;
}

void pkgfn_decodeURI_static_init(void)
{
}
