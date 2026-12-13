/* flash/display/GraphicsPathCommand.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

int32_t GraphicsPathCommand_NO_OP = 0;
int32_t GraphicsPathCommand_MOVE_TO = 1;
int32_t GraphicsPathCommand_LINE_TO = 2;
int32_t GraphicsPathCommand_CURVE_TO = 3;
int32_t GraphicsPathCommand_WIDE_MOVE_TO = 4;
int32_t GraphicsPathCommand_WIDE_LINE_TO = 5;

const As3Class GraphicsPathCommand_class = {
	"GraphicsPathCommand", NULL, (void *(*)(void))GraphicsPathCommand_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

GraphicsPathCommand *GraphicsPathCommand_new(void)
{
	GraphicsPathCommand *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &GraphicsPathCommand_class;
	GraphicsPathCommand_fields((GraphicsPathCommand *)self);
	GraphicsPathCommand_ctor(self);
	return self;
}

void GraphicsPathCommand_ctor(GraphicsPathCommand *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void GraphicsPathCommand_fields(GraphicsPathCommand *self)
{
}

void GraphicsPathCommand_static_init(void)
{
}
