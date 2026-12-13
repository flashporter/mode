/* flash/display3D/IndexBuffer3D.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef IndexBuffer3D_gcRefs[] = {
	{(uint16_t)offsetof(IndexBuffer3D, data), 0},
};
const As3Class IndexBuffer3D_class = {
	"IndexBuffer3D", NULL, NULL,
	.gcRefs = IndexBuffer3D_gcRefs,
	.gcRefCount = 1,
};

IndexBuffer3D *IndexBuffer3D_new(int32_t numIndices)
{
	IndexBuffer3D *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &IndexBuffer3D_class;
	IndexBuffer3D_fields((IndexBuffer3D *)self);
	IndexBuffer3D_ctor(self, numIndices);
	return self;
}

void IndexBuffer3D_ctor(IndexBuffer3D *self, int32_t numIndices)
{
	self->numIndices = numIndices;
	AS3_STORE_FIELD(As3List *, self, self->data, Vector_make(List_filled(numIndices, any_num(0)), false));
}

void IndexBuffer3D_uploadFromVector(IndexBuffer3D *self, As3List *source, int32_t startOffset, int32_t count)
{
	int32_t i = 0;
	AS3_SELF(self);
	for (i = 0; i < count; i++) {
		List_set(self->data, (int32_t)(uint32_t)(((int64_t)startOffset + i)), any_num(AS3_UINT(any_to_num(List_get(source, i)))));
	}
}

void IndexBuffer3D_uploadFromByteArray(IndexBuffer3D *self, As3Bytes *source, uint32_t byteArrayOffset, int32_t startOffset, int32_t count)
{
	uint32_t was = 0;
	int32_t i = 0;
	As3List *_t1;
	int64_t _t2;
	uint32_t _t3;
	AS3_SELF(self);
	was = AS3_NN(As3Bytes *, source)->position;
	AS3_NN(As3Bytes *, source)->position = byteArrayOffset;
	for (i = 0; i < count; i++) {
		_t1 = self->data, _t2 = ((int64_t)startOffset + i), _t3 = As3Bytes_readUnsignedInt(source), List_set(_t1, (int32_t)(uint32_t)(_t2), any_num(_t3));
	}
	AS3_NN(As3Bytes *, source)->position = was;
}

void IndexBuffer3D_dispose(IndexBuffer3D *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3List *, self, self->data, NULL);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void IndexBuffer3D_fields(IndexBuffer3D *self)
{
}

void IndexBuffer3D_static_init(void)
{
}
