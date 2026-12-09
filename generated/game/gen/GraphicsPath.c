/* flash/display/GraphicsPath.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class GraphicsPath_class = {
	"GraphicsPath", NULL, NULL,
};

GraphicsPath *GraphicsPath_new(As3List *commands, As3List *data, const char *winding)
{
	GraphicsPath *self = as3_alloc_obj(sizeof *self);
	self->klass = &GraphicsPath_class;
	GraphicsPath_fields((GraphicsPath *)self);
	GraphicsPath_ctor(self, commands, data, winding);
	return self;
}

void GraphicsPath_ctor(GraphicsPath *self, As3List *commands, As3List *data, const char *winding)
{
	AS3_STORE_WB(As3List *, self->commands, commands);
	AS3_STORE_WB(As3List *, self->data, data);
	AS3_STORE_WB(const char *, self->winding, winding);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void GraphicsPath_fields(GraphicsPath *self)
{
}

void GraphicsPath_static_init(void)
{
}
