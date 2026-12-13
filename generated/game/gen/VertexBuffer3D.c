/* flash/display3D/VertexBuffer3D.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef VertexBuffer3D_gcRefs[] = {
	{(uint16_t)offsetof(VertexBuffer3D, data), 0},
};
const As3Class VertexBuffer3D_class = {
	"VertexBuffer3D", NULL, NULL,
	.gcRefs = VertexBuffer3D_gcRefs,
	.gcRefCount = 1,
};

VertexBuffer3D *VertexBuffer3D_new(int32_t numVertices, int32_t data32PerVertex)
{
	VertexBuffer3D *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &VertexBuffer3D_class;
	VertexBuffer3D_fields((VertexBuffer3D *)self);
	VertexBuffer3D_ctor(self, numVertices, data32PerVertex);
	return self;
}

void VertexBuffer3D_ctor(VertexBuffer3D *self, int32_t numVertices, int32_t data32PerVertex)
{
	self->numVertices = numVertices;
	self->data32PerVertex = data32PerVertex;
	AS3_STORE_FIELD(As3List *, self, self->data, Vector_make(List_filled(AS3_INT(((Number)numVertices * data32PerVertex)), any_num(0)), false));
}

void VertexBuffer3D_uploadFromVector(VertexBuffer3D *self, As3List *source, int32_t startVertex, int32_t numVertices)
{
	int32_t at = 0;
	int32_t n = 0;
	int32_t i = 0;
	AS3_SELF(self);
	at = AS3_INT(((Number)startVertex * self->data32PerVertex));
	n = AS3_INT(((Number)numVertices * self->data32PerVertex));
	for (i = 0; i < n; i++) {
		List_set(self->data, (int32_t)(uint32_t)(((int64_t)at + i)), any_num(any_to_num(List_get(source, i))));
	}
}

void VertexBuffer3D_uploadFromByteArray(VertexBuffer3D *self, As3Bytes *source, uint32_t byteArrayOffset, int32_t startVertex, int32_t numVertices)
{
	uint32_t was = 0;
	int32_t at = 0;
	int32_t n = 0;
	int32_t i = 0;
	As3List *_t1;
	int64_t _t2;
	Number _t3;
	AS3_SELF(self);
	was = AS3_NN(As3Bytes *, source)->position;
	AS3_NN(As3Bytes *, source)->position = byteArrayOffset;
	at = AS3_INT(((Number)startVertex * self->data32PerVertex));
	n = AS3_INT(((Number)numVertices * self->data32PerVertex));
	for (i = 0; i < n; i++) {
		_t1 = self->data, _t2 = ((int64_t)at + i), _t3 = As3Bytes_readFloat(source), List_set(_t1, (int32_t)(uint32_t)(_t2), any_num(_t3));
	}
	AS3_NN(As3Bytes *, source)->position = was;
}

void VertexBuffer3D_dispose(VertexBuffer3D *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3List *, self, self->data, NULL);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void VertexBuffer3D_fields(VertexBuffer3D *self)
{
}

void VertexBuffer3D_static_init(void)
{
}
