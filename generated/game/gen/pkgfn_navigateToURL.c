/* flash/net/navigateToURL.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_navigateToURL_class = {
	"pkgfn_navigateToURL", NULL, (void *(*)(void))pkgfn_navigateToURL_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_navigateToURL *pkgfn_navigateToURL_new(void)
{
	pkgfn_navigateToURL *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_navigateToURL_class;
	pkgfn_navigateToURL_ctor(self);
	return self;
}

void pkgfn_navigateToURL_ctor(pkgfn_navigateToURL *self)
{
}

void pkgfn_navigateToURL_call(URLRequest *request, const char *window)
{
	const char *_t1;
	_t1 = AS3_CAT("navigateToURL: ", (((request != NULL) ? AS3_NN(URLRequest *, request)->url : "null"))), (As3_traceOn ? as3_trace(_t1) : (void)0);
}

void pkgfn_navigateToURL_static_init(void)
{
}
