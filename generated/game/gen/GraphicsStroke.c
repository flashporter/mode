/* flash/display/GraphicsStroke.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef GraphicsStroke_gcRefs[] = {
	{(uint16_t)offsetof(GraphicsStroke, scaleMode), 0},
	{(uint16_t)offsetof(GraphicsStroke, caps), 0},
	{(uint16_t)offsetof(GraphicsStroke, joints), 0},
	{(uint16_t)offsetof(GraphicsStroke, fill), 0},
};
const As3Class GraphicsStroke_class = {
	"GraphicsStroke", NULL, NULL,
	.gcRefs = GraphicsStroke_gcRefs,
	.gcRefCount = 4,
};

GraphicsStroke *GraphicsStroke_new(Number thickness, bool pixelHinting, const char *scaleMode, const char *caps, const char *joints, Number miterLimit, void *fill)
{
	GraphicsStroke *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &GraphicsStroke_class;
	GraphicsStroke_fields((GraphicsStroke *)self);
	GraphicsStroke_ctor(self, thickness, pixelHinting, scaleMode, caps, joints, miterLimit, fill);
	return self;
}

void GraphicsStroke_ctor(GraphicsStroke *self, Number thickness, bool pixelHinting, const char *scaleMode, const char *caps, const char *joints, Number miterLimit, void *fill)
{
	self->thickness = thickness;
	self->pixelHinting = pixelHinting;
	AS3_STORE_FIELD(const char *, self, self->scaleMode, scaleMode);
	AS3_STORE_FIELD(const char *, self, self->caps, caps);
	AS3_STORE_FIELD(const char *, self, self->joints, joints);
	self->miterLimit = miterLimit;
	AS3_STORE_FIELD(void *, self, self->fill, fill);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void GraphicsStroke_fields(GraphicsStroke *self)
{
	self->thickness = NAN;
	self->miterLimit = NAN;
}

void GraphicsStroke_static_init(void)
{
}
