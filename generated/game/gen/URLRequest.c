/* flash/net/URLRequest.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef URLRequest_gcRefs[] = {
	{(uint16_t)offsetof(URLRequest, url), 0},
	{(uint16_t)offsetof(URLRequest, method), 0},
	{(uint16_t)offsetof(URLRequest, data), 1},
	{(uint16_t)offsetof(URLRequest, contentType), 0},
	{(uint16_t)offsetof(URLRequest, requestHeaders), 0},
	{(uint16_t)offsetof(URLRequest, digest), 0},
	{(uint16_t)offsetof(URLRequest, userAgent), 0},
};
const As3Class URLRequest_class = {
	"URLRequest", NULL, NULL,
	.gcRefs = URLRequest_gcRefs,
	.gcRefCount = 7,
};

URLRequest *URLRequest_new(const char *url)
{
	URLRequest *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &URLRequest_class;
	URLRequest_fields((URLRequest *)self);
	URLRequest_ctor(self, url);
	return self;
}

void URLRequest_ctor(URLRequest *self, const char *url)
{
	AS3_STORE_FIELD(const char *, self, self->url, url);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void URLRequest_fields(URLRequest *self)
{
	AS3_STORE_FIELD(const char *, self, self->method, "GET");
	self->data = ANY_NULL;
	AS3_STORE_FIELD(const char *, self, self->contentType, "application/x-www-form-urlencoded");
	AS3_STORE_FIELD(As3List *, self, self->requestHeaders, List_new());
	self->followRedirects = true;
	self->cacheResponse = true;
	self->useCache = true;
	self->manageCookies = true;
	self->idleTimeout = 0;
	AS3_STORE_FIELD(const char *, self, self->userAgent, "as2c");
	self->authenticate = true;
}

void URLRequest_static_init(void)
{
}
