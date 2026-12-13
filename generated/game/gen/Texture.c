/* flash/display3D/textures/Texture.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef Texture_gcRefs[] = {
	{(uint16_t)offsetof(Texture, bitmapData), 0},
	{(uint16_t)offsetof(Texture, format), 0},
};
const As3Class Texture_class = {
	"Texture", NULL, NULL,
	.gcRefs = Texture_gcRefs,
	.gcRefCount = 2,
};

Texture *Texture_new(int32_t width, int32_t height, const char *format)
{
	Texture *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Texture_class;
	Texture_fields((Texture *)self);
	Texture_ctor(self, width, height, format);
	return self;
}

void Texture_ctor(Texture *self, int32_t width, int32_t height, const char *format)
{
	self->width = width;
	self->height = height;
	AS3_STORE_FIELD(const char *, self, self->format, format);
}

void Texture_uploadFromBitmapData(Texture *self, BitmapData *source, uint32_t miplevel)
{
	AS3_SELF(self);
	if (((int64_t)miplevel != (int64_t)0) || (source == NULL)) {
		return;
	}
	/* a copy, as Flash's upload is: the texture does not follow later writes to the source */
	AS3_STORE_FIELD(BitmapData *, self, self->bitmapData, BitmapData_clone((BitmapData *)source));
	self->width = source->width;
	self->height = source->height;
}

void Texture_uploadFromByteArray(Texture *self, As3Bytes *data, uint32_t byteArrayOffset, uint32_t miplevel)
{
	AS3_SELF(self);
	/* accepted and not drawn (milestone 1: uploadFromBitmapData only) */
}

void Texture_uploadCompressedTextureFromByteArray(Texture *self, As3Bytes *data, uint32_t byteArrayOffset, bool async)
{
	AS3_SELF(self);
	/* accepted and not drawn: ATF / DXT is a later step (milestone 1) */
}

void Texture_dispose(Texture *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(BitmapData *, self, self->bitmapData, NULL);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Texture_fields(Texture *self)
{
}

void Texture_static_init(void)
{
}
