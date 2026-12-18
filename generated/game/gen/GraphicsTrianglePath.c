/* flash/display/GraphicsTrianglePath.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef GraphicsTrianglePath_gcRefs[] = {
	{(uint16_t)offsetof(GraphicsTrianglePath, indices), 0},
	{(uint16_t)offsetof(GraphicsTrianglePath, vertices), 0},
	{(uint16_t)offsetof(GraphicsTrianglePath, uvtData), 0},
	{(uint16_t)offsetof(GraphicsTrianglePath, culling), 0},
};
const As3Class GraphicsTrianglePath_class = {
	"GraphicsTrianglePath", NULL, NULL,
	.gcRefs = GraphicsTrianglePath_gcRefs,
	.gcRefCount = 4,
};

GraphicsTrianglePath *GraphicsTrianglePath_new(As3List *indices, As3List *vertices, As3List *uvtData, const char *culling)
{
	GraphicsTrianglePath *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &GraphicsTrianglePath_class;
	GraphicsTrianglePath_fields((GraphicsTrianglePath *)self);
	GraphicsTrianglePath_ctor(self, indices, vertices, uvtData, culling);
	return self;
}

void GraphicsTrianglePath_ctor(GraphicsTrianglePath *self, As3List *indices, As3List *vertices, As3List *uvtData, const char *culling)
{
	AS3_STORE_FIELD(As3List *, self, self->indices, indices);
	AS3_STORE_FIELD(As3List *, self, self->vertices, vertices);
	AS3_STORE_FIELD(As3List *, self, self->uvtData, uvtData);
	AS3_STORE_FIELD(const char *, self, self->culling, culling);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void GraphicsTrianglePath_fields(GraphicsTrianglePath *self)
{
}

void GraphicsTrianglePath_static_init(void)
{
}
