/* flash/geom/Matrix3D.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef Matrix3D_gcRefs[] = {
	{(uint16_t)offsetof(Matrix3D, m), 0},
};
const As3Class Matrix3D_class = {
	"Matrix3D", NULL, NULL,
	.gcRefs = Matrix3D_gcRefs,
	.gcRefCount = 1,
};

Matrix3D *Matrix3D_new(As3List *v)
{
	Matrix3D *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Matrix3D_class;
	Matrix3D_fields((Matrix3D *)self);
	Matrix3D_ctor(self, v);
	return self;
}

void Matrix3D_ctor(Matrix3D *self, As3List *v)
{
	int32_t i = 0;
	AS3_STORE_FIELD(As3List *, self, self->m, Vector_make(List_filled(16, any_num(0)), false));
	if ((v != NULL) && ((int64_t)(AS3_NN(As3List *, v)->length) >= (int64_t)16)) {
		for (i = 0; i < 16; i++) {
			List_set(self->m, i, any_num(any_to_num(List_get(v, i))));
		}
	} else {
		Matrix3D_identity((Matrix3D *)self);
	}
}

As3List *Matrix3D_get_rawData(Matrix3D *self)
{
	As3List *out = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	out = Vector_make(List_filled(16, any_num(0)), false);
	for (i = 0; i < 16; i++) {
		List_set(out, i, any_num(any_to_num(List_get(self->m, i))));
	}
	return out;
	return NULL;
}

void Matrix3D_set_rawData(Matrix3D *self, As3List *v)
{
	int32_t i = 0;
	AS3_SELF(self);
	for (i = 0; i < 16; i++) {
		List_set(self->m, i, any_num(any_to_num(List_get(v, i))));
	}
}

Vector3D *Matrix3D_get_position(Matrix3D *self)
{
	AS3_SELF(self);
	return Vector3D_new(any_to_num(List_get(self->m, 12)), any_to_num(List_get(self->m, 13)), any_to_num(List_get(self->m, 14)), 0);
	return NULL;
}

void Matrix3D_set_position(Matrix3D *self, Vector3D *p)
{
	AS3_SELF(self);
	List_set(self->m, 12, any_num(AS3_NN(Vector3D *, p)->x));
	List_set(self->m, 13, any_num(AS3_NN(Vector3D *, p)->y));
	List_set(self->m, 14, any_num(AS3_NN(Vector3D *, p)->z));
}

Number Matrix3D_get_determinant(Matrix3D *self)
{
	AS3_SELF(self);
	return (((((((((any_to_num(List_get(self->m, 0)) * any_to_num(List_get(self->m, 5))) - (any_to_num(List_get(self->m, 4)) * any_to_num(List_get(self->m, 1))))) * (((any_to_num(List_get(self->m, 10)) * any_to_num(List_get(self->m, 15))) - (any_to_num(List_get(self->m, 14)) * any_to_num(List_get(self->m, 11)))))) - ((((any_to_num(List_get(self->m, 0)) * any_to_num(List_get(self->m, 9))) - (any_to_num(List_get(self->m, 8)) * any_to_num(List_get(self->m, 1))))) * (((any_to_num(List_get(self->m, 6)) * any_to_num(List_get(self->m, 15))) - (any_to_num(List_get(self->m, 14)) * any_to_num(List_get(self->m, 7))))))) + ((((any_to_num(List_get(self->m, 0)) * any_to_num(List_get(self->m, 13))) - (any_to_num(List_get(self->m, 12)) * any_to_num(List_get(self->m, 1))))) * (((any_to_num(List_get(self->m, 6)) * any_to_num(List_get(self->m, 11))) - (any_to_num(List_get(self->m, 10)) * any_to_num(List_get(self->m, 7))))))) + ((((any_to_num(List_get(self->m, 4)) * any_to_num(List_get(self->m, 9))) - (any_to_num(List_get(self->m, 8)) * any_to_num(List_get(self->m, 5))))) * (((any_to_num(List_get(self->m, 2)) * any_to_num(List_get(self->m, 15))) - (any_to_num(List_get(self->m, 14)) * any_to_num(List_get(self->m, 3))))))) - ((((any_to_num(List_get(self->m, 4)) * any_to_num(List_get(self->m, 13))) - (any_to_num(List_get(self->m, 12)) * any_to_num(List_get(self->m, 5))))) * (((any_to_num(List_get(self->m, 2)) * any_to_num(List_get(self->m, 11))) - (any_to_num(List_get(self->m, 10)) * any_to_num(List_get(self->m, 3))))))) + ((((any_to_num(List_get(self->m, 8)) * any_to_num(List_get(self->m, 13))) - (any_to_num(List_get(self->m, 12)) * any_to_num(List_get(self->m, 9))))) * (((any_to_num(List_get(self->m, 2)) * any_to_num(List_get(self->m, 7))) - (any_to_num(List_get(self->m, 6)) * any_to_num(List_get(self->m, 3)))))));
	return NAN;
}

void Matrix3D_identity(Matrix3D *self)
{
	int32_t i = 0;
	AS3_SELF(self);
	for (i = 0; i < 16; i++) {
		List_set(self->m, i, any_num((((as3_mod(i, 5) == 0)) ? 1 : 0)));
	}
}

Matrix3D *Matrix3D_clone(Matrix3D *self)
{
	AS3_SELF(self);
	return Matrix3D_new(self->m);
	return NULL;
}

void Matrix3D_copyFrom(Matrix3D *self, Matrix3D *a)
{
	AS3_SELF(self);
	Matrix3D_set_rawData((Matrix3D *)self, Matrix3D_get_rawData(a));
}

void Matrix3D_copyRawDataFrom(Matrix3D *self, As3List *v, uint32_t index_, bool transpose)
{
	int32_t i = 0;
	As3List *_t1;
	Number _t2;
	Number _t3;
	Number _t4;
	AS3_SELF(self);
	for (i = 0; i < 16; i++) {
		_t1 = self->m, _t3 = (transpose ? (_t2 = ((as3_mod(i, 4)) * 4), (_t2 + AS3_INT(((Number)i / 4)))) : i), _t4 = any_to_num(List_get(v, (int32_t)(uint32_t)(((int64_t)index_ + i)))), List_set(_t1, AS3_INT(_t3), any_num(_t4));
	}
}

void Matrix3D_copyRawDataTo(Matrix3D *self, As3List *v, uint32_t index_, bool transpose)
{
	int32_t i = 0;
	As3List *_t1;
	int64_t _t2;
	As3List *_t3;
	Number _t4;
	Number _t5;
	Number _t6;
	AS3_SELF(self);
	for (i = 0; i < 16; i++) {
		_t1 = v, _t2 = ((int64_t)index_ + i), _t6 = (_t3 = self->m, _t5 = (transpose ? (_t4 = ((as3_mod(i, 4)) * 4), (_t4 + AS3_INT(((Number)i / 4)))) : i), any_to_num(List_get(_t3, AS3_INT(_t5)))), List_set(_t1, (int32_t)(uint32_t)(_t2), any_num(_t6));
	}
}

/* this = a * b (column-major: apply b, then a) */
As3List *Matrix3D_mul(As3List *a, As3List *b)
{
	As3List *out = NULL;
	int32_t c = 0;
	int32_t r = 0;
	out = Vector_make(List_filled(16, any_num(0)), false);
	for (c = 0; c < 4; c++) {
		for (r = 0; r < 4; r++) {
			List_set(out, AS3_INT((((Number)c * 4) + r)), any_num(((((any_to_num(List_get(a, r)) * any_to_num(List_get(b, AS3_INT(((Number)c * 4))))) + (any_to_num(List_get(a, (int32_t)(uint32_t)(((int64_t)4 + r)))) * any_to_num(List_get(b, AS3_INT((((Number)c * 4) + 1)))))) + (any_to_num(List_get(a, (int32_t)(uint32_t)(((int64_t)8 + r)))) * any_to_num(List_get(b, AS3_INT((((Number)c * 4) + 2)))))) + (any_to_num(List_get(a, (int32_t)(uint32_t)(((int64_t)12 + r)))) * any_to_num(List_get(b, AS3_INT((((Number)c * 4) + 3))))))));
		}
	}
	return out;
	return NULL;
}

void Matrix3D_append(Matrix3D *self, Matrix3D *lhs)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3List *, self, self->m, Matrix3D_mul(AS3_NN(Matrix3D *, lhs)->m, self->m));
}

void Matrix3D_prepend(Matrix3D *self, Matrix3D *rhs)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3List *, self, self->m, Matrix3D_mul(self->m, AS3_NN(Matrix3D *, rhs)->m));
}

Matrix3D *Matrix3D_translation(Number x, Number y, Number z)
{
	Matrix3D *t = NULL;
	t = Matrix3D_new(NULL);
	List_set(AS3_NN(Matrix3D *, t)->m, 12, any_num(x));
	List_set(AS3_NN(Matrix3D *, t)->m, 13, any_num(y));
	List_set(AS3_NN(Matrix3D *, t)->m, 14, any_num(z));
	return t;
	return NULL;
}

Matrix3D *Matrix3D_scaling(Number x, Number y, Number z)
{
	Matrix3D *t = NULL;
	t = Matrix3D_new(NULL);
	List_set(AS3_NN(Matrix3D *, t)->m, 0, any_num(x));
	List_set(AS3_NN(Matrix3D *, t)->m, 5, any_num(y));
	List_set(AS3_NN(Matrix3D *, t)->m, 10, any_num(z));
	return t;
	return NULL;
}

Matrix3D *Matrix3D_rotation(Number degrees, Vector3D *axis, Vector3D *pivot)
{
	Vector3D *a = NULL;
	Number r = NAN;
	Number c = NAN;
	Number s = NAN;
	Number t = NAN;
	Number x = NAN;
	Number y = NAN;
	Number z = NAN;
	Matrix3D *out = NULL;
	As3List *v = NULL;
	int32_t i = 0;
	a = Vector3D_clone((Vector3D *)axis);
	Vector3D_normalize((Vector3D *)a);
	r = ((Number)(degrees * Math_PI) / 180);
	c = cos(r);
	s = sin(r);
	t = (1 - c);
	x = AS3_NN(Vector3D *, a)->x;
	y = AS3_NN(Vector3D *, a)->y;
	z = AS3_NN(Vector3D *, a)->z;
	out = Matrix3D_new(NULL);
	v = LIST(any_num((((t * x) * x) + c)), any_num((((t * x) * y) + (s * z))), any_num((((t * x) * z) - (s * y))), any_num(0), any_num((((t * x) * y) - (s * z))), any_num((((t * y) * y) + c)), any_num((((t * y) * z) + (s * x))), any_num(0), any_num((((t * x) * z) + (s * y))), any_num((((t * y) * z) - (s * x))), any_num((((t * z) * z) + c)), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1));
	for (i = 0; i < 16; i++) {
		List_set(AS3_NN(Matrix3D *, out)->m, i, any_num(any_to_num(List_get(v, i))));
	}
	if (pivot != NULL) {
		Matrix3D_prepend((Matrix3D *)out, Matrix3D_translation((-(AS3_NN(Vector3D *, pivot)->x)), (-(AS3_NN(Vector3D *, pivot)->y)), (-(AS3_NN(Vector3D *, pivot)->z))));
		Matrix3D_append((Matrix3D *)out, Matrix3D_translation(AS3_NN(Vector3D *, pivot)->x, AS3_NN(Vector3D *, pivot)->y, AS3_NN(Vector3D *, pivot)->z));
	}
	return out;
	return NULL;
}

void Matrix3D_appendTranslation(Matrix3D *self, Number x, Number y, Number z)
{
	AS3_SELF(self);
	Matrix3D_append((Matrix3D *)self, Matrix3D_translation(x, y, z));
}

void Matrix3D_prependTranslation(Matrix3D *self, Number x, Number y, Number z)
{
	AS3_SELF(self);
	Matrix3D_prepend((Matrix3D *)self, Matrix3D_translation(x, y, z));
}

void Matrix3D_appendScale(Matrix3D *self, Number x, Number y, Number z)
{
	AS3_SELF(self);
	Matrix3D_append((Matrix3D *)self, Matrix3D_scaling(x, y, z));
}

void Matrix3D_prependScale(Matrix3D *self, Number x, Number y, Number z)
{
	AS3_SELF(self);
	Matrix3D_prepend((Matrix3D *)self, Matrix3D_scaling(x, y, z));
}

void Matrix3D_appendRotation(Matrix3D *self, Number degrees, Vector3D *axis, Vector3D *pivot)
{
	AS3_SELF(self);
	Matrix3D_append((Matrix3D *)self, Matrix3D_rotation(degrees, axis, pivot));
}

void Matrix3D_prependRotation(Matrix3D *self, Number degrees, Vector3D *axis, Vector3D *pivot)
{
	AS3_SELF(self);
	Matrix3D_prepend((Matrix3D *)self, Matrix3D_rotation(degrees, axis, pivot));
}

/* the matrix that puts pos at the origin of a frame whose +z axis points to at */
/* (rawData is column-major: the first column is the x axis) */
void Matrix3D_pointAt(Matrix3D *self, Vector3D *pos, Vector3D *at, Vector3D *up)
{
	Vector3D *dir = NULL;
	Vector3D *upAxis = NULL;
	Vector3D *right = NULL;
	Vector3D *trueUp = NULL;
	AS3_SELF(self);
	dir = Vector3D_subtract((Vector3D *)at, pos);
	Vector3D_normalize((Vector3D *)dir);
	upAxis = ((up != NULL) ? up : Vector3D_new(0, 1, 0, 0));
	right = Vector3D_crossProduct((Vector3D *)upAxis, dir);
	Vector3D_normalize((Vector3D *)right);
	trueUp = Vector3D_crossProduct((Vector3D *)dir, right);
	List_set(self->m, 0, any_num(AS3_NN(Vector3D *, right)->x));
	List_set(self->m, 1, any_num(AS3_NN(Vector3D *, right)->y));
	List_set(self->m, 2, any_num(AS3_NN(Vector3D *, right)->z));
	List_set(self->m, 3, any_num(0));
	List_set(self->m, 4, any_num(AS3_NN(Vector3D *, trueUp)->x));
	List_set(self->m, 5, any_num(AS3_NN(Vector3D *, trueUp)->y));
	List_set(self->m, 6, any_num(AS3_NN(Vector3D *, trueUp)->z));
	List_set(self->m, 7, any_num(0));
	List_set(self->m, 8, any_num(AS3_NN(Vector3D *, dir)->x));
	List_set(self->m, 9, any_num(AS3_NN(Vector3D *, dir)->y));
	List_set(self->m, 10, any_num(AS3_NN(Vector3D *, dir)->z));
	List_set(self->m, 11, any_num(0));
	List_set(self->m, 12, any_num(AS3_NN(Vector3D *, pos)->x));
	List_set(self->m, 13, any_num(AS3_NN(Vector3D *, pos)->y));
	List_set(self->m, 14, any_num(AS3_NN(Vector3D *, pos)->z));
	List_set(self->m, 15, any_num(1));
}

Vector3D *Matrix3D_transformVector(Matrix3D *self, Vector3D *v)
{
	AS3_SELF(self);
	return Vector3D_new(((((any_to_num(List_get(self->m, 0)) * AS3_NN(Vector3D *, v)->x) + (any_to_num(List_get(self->m, 4)) * AS3_NN(Vector3D *, v)->y)) + (any_to_num(List_get(self->m, 8)) * AS3_NN(Vector3D *, v)->z)) + any_to_num(List_get(self->m, 12))), ((((any_to_num(List_get(self->m, 1)) * AS3_NN(Vector3D *, v)->x) + (any_to_num(List_get(self->m, 5)) * AS3_NN(Vector3D *, v)->y)) + (any_to_num(List_get(self->m, 9)) * AS3_NN(Vector3D *, v)->z)) + any_to_num(List_get(self->m, 13))), ((((any_to_num(List_get(self->m, 2)) * AS3_NN(Vector3D *, v)->x) + (any_to_num(List_get(self->m, 6)) * AS3_NN(Vector3D *, v)->y)) + (any_to_num(List_get(self->m, 10)) * AS3_NN(Vector3D *, v)->z)) + any_to_num(List_get(self->m, 14))), ((((any_to_num(List_get(self->m, 3)) * AS3_NN(Vector3D *, v)->x) + (any_to_num(List_get(self->m, 7)) * AS3_NN(Vector3D *, v)->y)) + (any_to_num(List_get(self->m, 11)) * AS3_NN(Vector3D *, v)->z)) + any_to_num(List_get(self->m, 15))));
	return NULL;
}

Vector3D *Matrix3D_deltaTransformVector(Matrix3D *self, Vector3D *v)
{
	AS3_SELF(self);
	return Vector3D_new((((any_to_num(List_get(self->m, 0)) * AS3_NN(Vector3D *, v)->x) + (any_to_num(List_get(self->m, 4)) * AS3_NN(Vector3D *, v)->y)) + (any_to_num(List_get(self->m, 8)) * AS3_NN(Vector3D *, v)->z)), (((any_to_num(List_get(self->m, 1)) * AS3_NN(Vector3D *, v)->x) + (any_to_num(List_get(self->m, 5)) * AS3_NN(Vector3D *, v)->y)) + (any_to_num(List_get(self->m, 9)) * AS3_NN(Vector3D *, v)->z)), (((any_to_num(List_get(self->m, 2)) * AS3_NN(Vector3D *, v)->x) + (any_to_num(List_get(self->m, 6)) * AS3_NN(Vector3D *, v)->y)) + (any_to_num(List_get(self->m, 10)) * AS3_NN(Vector3D *, v)->z)), 0);
	return NULL;
}

void Matrix3D_transformVectors(Matrix3D *self, As3List *vin, As3List *vout)
{
	int32_t i = 0;
	Vector3D *p = NULL;
	AS3_SELF(self);
	for (i = 0; (int64_t)((int64_t)i + 2) < (int64_t)(AS3_NN(As3List *, vin)->length); i += 3) {
		p = Matrix3D_transformVector((Matrix3D *)self, Vector3D_new(any_to_num(List_get(vin, i)), any_to_num(List_get(vin, (int32_t)(uint32_t)(((int64_t)i + 1)))), any_to_num(List_get(vin, (int32_t)(uint32_t)(((int64_t)i + 2)))), 0));
		List_set(vout, i, any_num(AS3_NN(Vector3D *, p)->x));
		List_set(vout, (int32_t)(uint32_t)(((int64_t)i + 1)), any_num(AS3_NN(Vector3D *, p)->y));
		List_set(vout, (int32_t)(uint32_t)(((int64_t)i + 2)), any_num(AS3_NN(Vector3D *, p)->z));
	}
}

void Matrix3D_transpose(Matrix3D *self)
{
	As3List *t = NULL;
	int32_t i = 0;
	As3List *_t1;
	int32_t _t2;
	As3List *_t3;
	Number _t4;
	Number _t5;
	Number _t6;
	AS3_SELF(self);
	t = Matrix3D_get_rawData(self);
	for (i = 0; i < 16; i++) {
		_t1 = self->m, _t2 = i, _t6 = (_t3 = t, _t5 = (_t4 = ((as3_mod(i, 4)) * 4), (_t4 + AS3_INT(((Number)i / 4)))), any_to_num(List_get(_t3, AS3_INT(_t5)))), List_set(_t1, _t2, any_num(_t6));
	}
}

bool Matrix3D_invert(Matrix3D *self)
{
	Number d = NAN;
	As3List *a = NULL;
	As3List *inv = NULL;
	Number det = NAN;
	int32_t i = 0;
	AS3_SELF(self);
	d = Matrix3D_get_determinant(self);
	if (Math_abs(d) < 1e-12) {
		return false;
	}
	a = Matrix3D_get_rawData(self);
	inv = Vector_make(List_filled(16, any_num(0)), false);
	List_set(inv, 0, any_num((((((((any_to_num(List_get(a, 5)) * any_to_num(List_get(a, 10))) * any_to_num(List_get(a, 15))) - ((any_to_num(List_get(a, 5)) * any_to_num(List_get(a, 11))) * any_to_num(List_get(a, 14)))) - ((any_to_num(List_get(a, 9)) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 15)))) + ((any_to_num(List_get(a, 9)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 14)))) + ((any_to_num(List_get(a, 13)) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 11)))) - ((any_to_num(List_get(a, 13)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 10))))));
	List_set(inv, 4, any_num(((((((((-(any_to_num(List_get(a, 4)))) * any_to_num(List_get(a, 10))) * any_to_num(List_get(a, 15))) + ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 11))) * any_to_num(List_get(a, 14)))) + ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 15)))) - ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 14)))) - ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 11)))) + ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 10))))));
	List_set(inv, 8, any_num((((((((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 9))) * any_to_num(List_get(a, 15))) - ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 11))) * any_to_num(List_get(a, 13)))) - ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 5))) * any_to_num(List_get(a, 15)))) + ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 13)))) + ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 5))) * any_to_num(List_get(a, 11)))) - ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 9))))));
	List_set(inv, 12, any_num(((((((((-(any_to_num(List_get(a, 4)))) * any_to_num(List_get(a, 9))) * any_to_num(List_get(a, 14))) + ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 10))) * any_to_num(List_get(a, 13)))) + ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 5))) * any_to_num(List_get(a, 14)))) - ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 13)))) - ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 5))) * any_to_num(List_get(a, 10)))) + ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 9))))));
	List_set(inv, 1, any_num(((((((((-(any_to_num(List_get(a, 1)))) * any_to_num(List_get(a, 10))) * any_to_num(List_get(a, 15))) + ((any_to_num(List_get(a, 1)) * any_to_num(List_get(a, 11))) * any_to_num(List_get(a, 14)))) + ((any_to_num(List_get(a, 9)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 15)))) - ((any_to_num(List_get(a, 9)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 14)))) - ((any_to_num(List_get(a, 13)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 11)))) + ((any_to_num(List_get(a, 13)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 10))))));
	List_set(inv, 5, any_num((((((((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 10))) * any_to_num(List_get(a, 15))) - ((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 11))) * any_to_num(List_get(a, 14)))) - ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 15)))) + ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 14)))) + ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 11)))) - ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 10))))));
	List_set(inv, 9, any_num(((((((((-(any_to_num(List_get(a, 0)))) * any_to_num(List_get(a, 9))) * any_to_num(List_get(a, 15))) + ((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 11))) * any_to_num(List_get(a, 13)))) + ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 15)))) - ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 13)))) - ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 11)))) + ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 9))))));
	List_set(inv, 13, any_num((((((((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 9))) * any_to_num(List_get(a, 14))) - ((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 10))) * any_to_num(List_get(a, 13)))) - ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 14)))) + ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 13)))) + ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 10)))) - ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 9))))));
	List_set(inv, 2, any_num((((((((any_to_num(List_get(a, 1)) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 15))) - ((any_to_num(List_get(a, 1)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 14)))) - ((any_to_num(List_get(a, 5)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 15)))) + ((any_to_num(List_get(a, 5)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 14)))) + ((any_to_num(List_get(a, 13)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 7)))) - ((any_to_num(List_get(a, 13)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 6))))));
	List_set(inv, 6, any_num(((((((((-(any_to_num(List_get(a, 0)))) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 15))) + ((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 14)))) + ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 15)))) - ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 14)))) - ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 7)))) + ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 6))))));
	List_set(inv, 10, any_num((((((((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 5))) * any_to_num(List_get(a, 15))) - ((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 13)))) - ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 15)))) + ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 13)))) + ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 7)))) - ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 5))))));
	List_set(inv, 14, any_num(((((((((-(any_to_num(List_get(a, 0)))) * any_to_num(List_get(a, 5))) * any_to_num(List_get(a, 14))) + ((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 13)))) + ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 14)))) - ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 13)))) - ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 6)))) + ((any_to_num(List_get(a, 12)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 5))))));
	List_set(inv, 3, any_num(((((((((-(any_to_num(List_get(a, 1)))) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 11))) + ((any_to_num(List_get(a, 1)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 10)))) + ((any_to_num(List_get(a, 5)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 11)))) - ((any_to_num(List_get(a, 5)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 10)))) - ((any_to_num(List_get(a, 9)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 7)))) + ((any_to_num(List_get(a, 9)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 6))))));
	List_set(inv, 7, any_num((((((((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 11))) - ((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 10)))) - ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 11)))) + ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 10)))) + ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 7)))) - ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 6))))));
	List_set(inv, 11, any_num(((((((((-(any_to_num(List_get(a, 0)))) * any_to_num(List_get(a, 5))) * any_to_num(List_get(a, 11))) + ((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 7))) * any_to_num(List_get(a, 9)))) + ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 11)))) - ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 9)))) - ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 7)))) + ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 3))) * any_to_num(List_get(a, 5))))));
	List_set(inv, 15, any_num((((((((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 5))) * any_to_num(List_get(a, 10))) - ((any_to_num(List_get(a, 0)) * any_to_num(List_get(a, 6))) * any_to_num(List_get(a, 9)))) - ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 10)))) + ((any_to_num(List_get(a, 4)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 9)))) + ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 1))) * any_to_num(List_get(a, 6)))) - ((any_to_num(List_get(a, 8)) * any_to_num(List_get(a, 2))) * any_to_num(List_get(a, 5))))));
	det = ((((any_to_num(List_get(a, 0)) * any_to_num(List_get(inv, 0))) + (any_to_num(List_get(a, 1)) * any_to_num(List_get(inv, 4)))) + (any_to_num(List_get(a, 2)) * any_to_num(List_get(inv, 8)))) + (any_to_num(List_get(a, 3)) * any_to_num(List_get(inv, 12))));
	for (i = 0; i < 16; i++) {
		List_set(self->m, i, any_num(((Number)(any_to_num(List_get(inv, i))) / det)));
	}
	return true;
	return false;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Matrix3D_fields(Matrix3D *self)
{
}

void Matrix3D_static_init(void)
{
}
