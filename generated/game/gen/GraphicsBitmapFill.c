/* flash/display/GraphicsBitmapFill.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class GraphicsBitmapFill_class = {
	"GraphicsBitmapFill", NULL, NULL,
};

GraphicsBitmapFill *GraphicsBitmapFill_new(BitmapData *bitmapData, Matrix *matrix, bool repeat, bool smooth)
{
	GraphicsBitmapFill *self = as3_alloc_obj(sizeof *self);
	self->klass = &GraphicsBitmapFill_class;
	GraphicsBitmapFill_fields((GraphicsBitmapFill *)self);
	GraphicsBitmapFill_ctor(self, bitmapData, matrix, repeat, smooth);
	return self;
}

void GraphicsBitmapFill_ctor(GraphicsBitmapFill *self, BitmapData *bitmapData, Matrix *matrix, bool repeat, bool smooth)
{
	AS3_STORE_FIELD(BitmapData *, self, self->bitmapData, bitmapData);
	AS3_STORE_FIELD(Matrix *, self, self->matrix, matrix);
	self->repeat = repeat;
	self->smooth = smooth;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void GraphicsBitmapFill_fields(GraphicsBitmapFill *self)
{
}

void GraphicsBitmapFill_static_init(void)
{
}
