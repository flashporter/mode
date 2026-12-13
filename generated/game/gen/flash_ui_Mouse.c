/* flash/ui/Mouse.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *flash_ui_Mouse_cursor = "auto";
bool flash_ui_Mouse_supportsCursor = false;
bool flash_ui_Mouse_supportsNativeCursor = false;
bool flash_ui_Mouse__hidden = false;

const As3Class flash_ui_Mouse_class = {
	"Mouse", NULL, (void *(*)(void))flash_ui_Mouse_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

flash_ui_Mouse *flash_ui_Mouse_new(void)
{
	flash_ui_Mouse *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &flash_ui_Mouse_class;
	flash_ui_Mouse_fields((flash_ui_Mouse *)self);
	flash_ui_Mouse_ctor(self);
	return self;
}

void flash_ui_Mouse_ctor(flash_ui_Mouse *self)
{
}

void flash_ui_Mouse_hide(void)
{
	flash_ui_Mouse__hidden = true;
}

void flash_ui_Mouse_show(void)
{
	flash_ui_Mouse__hidden = false;
}

bool flash_ui_Mouse_get_hidden(void)
{
	return flash_ui_Mouse__hidden;
	return false;
}

void flash_ui_Mouse_registerCursor(const char *name, Any cursor)
{
}

void flash_ui_Mouse_unregisterCursor(const char *name)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void flash_ui_Mouse_fields(flash_ui_Mouse *self)
{
}

void flash_ui_Mouse_static_init(void)
{
}
