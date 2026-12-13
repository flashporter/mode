/* flash/net/FileFilter.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef FileFilter_gcRefs[] = {
	{(uint16_t)offsetof(FileFilter, description), 0},
	{(uint16_t)offsetof(FileFilter, extension), 0},
	{(uint16_t)offsetof(FileFilter, macType), 0},
};
const As3Class FileFilter_class = {
	"FileFilter", NULL, NULL,
	.gcRefs = FileFilter_gcRefs,
	.gcRefCount = 3,
};

FileFilter *FileFilter_new(const char *description, const char *extension, const char *macType)
{
	FileFilter *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FileFilter_class;
	FileFilter_fields((FileFilter *)self);
	FileFilter_ctor(self, description, extension, macType);
	return self;
}

void FileFilter_ctor(FileFilter *self, const char *description, const char *extension, const char *macType)
{
	AS3_STORE_FIELD(const char *, self, self->description, description);
	AS3_STORE_FIELD(const char *, self, self->extension, extension);
	AS3_STORE_FIELD(const char *, self, self->macType, macType);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void FileFilter_fields(FileFilter *self)
{
}

void FileFilter_static_init(void)
{
}
