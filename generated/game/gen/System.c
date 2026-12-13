/* flash/system/System.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

bool System_useCodePage = false;

const As3Class System_class = {
	"System", NULL, (void *(*)(void))System_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

System *System_new(void)
{
	System *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &System_class;
	System_fields((System *)self);
	System_ctor(self);
	return self;
}

void System_ctor(System *self)
{
}

uint32_t System_get_totalMemory(void)
{
	return 0;
	return 0;
}

Number System_get_totalMemoryNumber(void)
{
	return 0;
	return NAN;
}

Number System_get_freeMemory(void)
{
	return 0;
	return NAN;
}

Number System_get_privateMemory(void)
{
	return 0;
	return NAN;
}

void System_gc(void)
{
}

void System_pauseForGCIfCollectionImminent(Number imminence)
{
}

void System_pause(void)
{
}

void System_resume(void)
{
}

void System_exit(uint32_t code)
{
}

void System_setClipboard(const char *string)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void System_fields(System *self)
{
}

void System_static_init(void)
{
}
