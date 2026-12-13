/* flash/geom/Vector3D.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

Vector3D *Vector3D_X_AXIS;
Vector3D *Vector3D_Y_AXIS;
Vector3D *Vector3D_Z_AXIS;

const As3Class Vector3D_class = {
	"Vector3D", NULL, NULL,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

Vector3D *Vector3D_new(Number x, Number y, Number z, Number w)
{
	if (!Vector3D_inited)
		Vector3D_static_init();
	Vector3D *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Vector3D_class;
	Vector3D_fields((Vector3D *)self);
	Vector3D_ctor(self, x, y, z, w);
	return self;
}

void Vector3D_ctor(Vector3D *self, Number x, Number y, Number z, Number w)
{
	self->x = x;
	self->y = y;
	self->z = z;
	self->w = w;
}

Number Vector3D_get_length(Vector3D *self)
{
	AS3_SELF(self);
	return Math_sqrt((((self->x * self->x) + (self->y * self->y)) + (self->z * self->z)));
	return NAN;
}

Number Vector3D_get_lengthSquared(Vector3D *self)
{
	AS3_SELF(self);
	return (((self->x * self->x) + (self->y * self->y)) + (self->z * self->z));
	return NAN;
}

Vector3D *Vector3D_add(Vector3D *self, Vector3D *a)
{
	AS3_SELF(self);
	return Vector3D_new((self->x + AS3_NN(Vector3D *, a)->x), (self->y + AS3_NN(Vector3D *, a)->y), (self->z + AS3_NN(Vector3D *, a)->z), 0);
	return NULL;
}

Vector3D *Vector3D_subtract(Vector3D *self, Vector3D *a)
{
	AS3_SELF(self);
	return Vector3D_new((self->x - AS3_NN(Vector3D *, a)->x), (self->y - AS3_NN(Vector3D *, a)->y), (self->z - AS3_NN(Vector3D *, a)->z), 0);
	return NULL;
}

Number Vector3D_dotProduct(Vector3D *self, Vector3D *a)
{
	AS3_SELF(self);
	return (((self->x * AS3_NN(Vector3D *, a)->x) + (self->y * AS3_NN(Vector3D *, a)->y)) + (self->z * AS3_NN(Vector3D *, a)->z));
	return NAN;
}

Vector3D *Vector3D_crossProduct(Vector3D *self, Vector3D *a)
{
	AS3_SELF(self);
	return Vector3D_new(((self->y * AS3_NN(Vector3D *, a)->z) - (self->z * AS3_NN(Vector3D *, a)->y)), ((self->z * AS3_NN(Vector3D *, a)->x) - (self->x * AS3_NN(Vector3D *, a)->z)), ((self->x * AS3_NN(Vector3D *, a)->y) - (self->y * AS3_NN(Vector3D *, a)->x)), 1);
	return NULL;
}

Vector3D *Vector3D_clone(Vector3D *self)
{
	AS3_SELF(self);
	return Vector3D_new(self->x, self->y, self->z, self->w);
	return NULL;
}

void Vector3D_copyFrom(Vector3D *self, Vector3D *a)
{
	AS3_SELF(self);
	self->x = AS3_NN(Vector3D *, a)->x;
	self->y = AS3_NN(Vector3D *, a)->y;
	self->z = AS3_NN(Vector3D *, a)->z;
	self->w = AS3_NN(Vector3D *, a)->w;
}

void Vector3D_setTo(Vector3D *self, Number x, Number y, Number z)
{
	AS3_SELF(self);
	self->x = x;
	self->y = y;
	self->z = z;
}

bool Vector3D_equals(Vector3D *self, Vector3D *a, bool allFour)
{
	AS3_SELF(self);
	return ((((self->x == AS3_NN(Vector3D *, a)->x) && (self->y == AS3_NN(Vector3D *, a)->y)) && (self->z == AS3_NN(Vector3D *, a)->z)) && ((!allFour || (self->w == AS3_NN(Vector3D *, a)->w))));
	return false;
}

bool Vector3D_nearEquals(Vector3D *self, Vector3D *a, Number tolerance, bool allFour)
{
	AS3_SELF(self);
	return ((((Math_abs((self->x - AS3_NN(Vector3D *, a)->x)) < tolerance) && (Math_abs((self->y - AS3_NN(Vector3D *, a)->y)) < tolerance)) && (Math_abs((self->z - AS3_NN(Vector3D *, a)->z)) < tolerance)) && ((!allFour || (Math_abs((self->w - AS3_NN(Vector3D *, a)->w)) < tolerance))));
	return false;
}

void Vector3D_incrementBy(Vector3D *self, Vector3D *a)
{
	AS3_SELF(self);
	self->x += AS3_NN(Vector3D *, a)->x;
	self->y += AS3_NN(Vector3D *, a)->y;
	self->z += AS3_NN(Vector3D *, a)->z;
}

void Vector3D_decrementBy(Vector3D *self, Vector3D *a)
{
	AS3_SELF(self);
	self->x -= AS3_NN(Vector3D *, a)->x;
	self->y -= AS3_NN(Vector3D *, a)->y;
	self->z -= AS3_NN(Vector3D *, a)->z;
}

void Vector3D_negate(Vector3D *self)
{
	AS3_SELF(self);
	self->x = (-self->x);
	self->y = (-self->y);
	self->z = (-self->z);
}

void Vector3D_scaleBy(Vector3D *self, Number s)
{
	AS3_SELF(self);
	self->x *= s;
	self->y *= s;
	self->z *= s;
}

Number Vector3D_normalize(Vector3D *self)
{
	Number l = NAN;
	AS3_SELF(self);
	l = Vector3D_get_length(self);
	if (l != 0) {
		self->x /= l;
		self->y /= l;
		self->z /= l;
	}
	return l;
	return NAN;
}

void Vector3D_project(Vector3D *self)
{
	AS3_SELF(self);
	self->x /= self->w;
	self->y /= self->w;
	self->z /= self->w;
}

Number Vector3D_angleBetween(Vector3D *a, Vector3D *b)
{
	return acos(((Number)(Vector3D_dotProduct((Vector3D *)a, b)) / ((Vector3D_get_length(a) * Vector3D_get_length(b)))));
	return NAN;
}

Number Vector3D_distance(Vector3D *a, Vector3D *b)
{
	return Vector3D_get_length(Vector3D_subtract((Vector3D *)a, b));
	return NAN;
}

const char *Vector3D_toString(Vector3D *self)
{
	AS3_SELF(self);
	return AS3_CAT("Vector3D(", as3_num_str(self->x), ", ", as3_num_str(self->y), ", ", as3_num_str(self->z), ")");
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Vector3D_fields(Vector3D *self)
{
	self->x = NAN;
	self->y = NAN;
	self->z = NAN;
	self->w = NAN;
}

bool Vector3D_inited;
void Vector3D_static_init(void)
{
	if (Vector3D_inited)
		return;
	Vector3D_inited = true;
	Vector3D_X_AXIS = Vector3D_new(1, 0, 0, 0);
	Vector3D_Y_AXIS = Vector3D_new(0, 1, 0, 0);
	Vector3D_Z_AXIS = Vector3D_new(0, 0, 1, 0);
}
