/* flash/geom/Transform.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef Transform_gcRefs[] = {
	{(uint16_t)offsetof(Transform, _o), 0},
	{(uint16_t)offsetof(Transform, _m3), 0},
	{(uint16_t)offsetof(Transform, _pp), 0},
};
const As3Class Transform_class = {
	"Transform", NULL, NULL,
	.gcRefs = Transform_gcRefs,
	.gcRefCount = 3,
};

Transform *Transform_new(DisplayObject *displayObject)
{
	Transform *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Transform_class;
	Transform_fields((Transform *)self);
	Transform_ctor(self, displayObject);
	return self;
}

void Transform_ctor(Transform *self, DisplayObject *displayObject)
{
	AS3_STORE_FIELD(DisplayObject *, self, self->_o, displayObject);
}

/* 3D: kept, not drawn in perspective (the display list draws in 2D) */
Matrix3D *Transform_get_matrix3D(Transform *self)
{
	AS3_SELF(self);
	return self->_m3;
	return NULL;
}

/* 3D: kept, not drawn in perspective (the display list draws in 2D) */
void Transform_set_matrix3D(Transform *self, Matrix3D *value)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(Matrix3D *, self, self->_m3, value);
}

PerspectiveProjection *Transform_get_perspectiveProjection(Transform *self)
{
	AS3_SELF(self);
	return self->_pp;
	return NULL;
}

void Transform_set_perspectiveProjection(Transform *self, PerspectiveProjection *value)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(PerspectiveProjection *, self, self->_pp, value);
}

Matrix3D *Transform_getRelativeMatrix3D(Transform *self, DisplayObject *relativeTo)
{
	AS3_SELF(self);
	return ((self->_m3 != NULL) ? Matrix3D_clone((Matrix3D *)self->_m3) : NULL);
	return NULL;
}

Matrix *Transform_get_matrix(Transform *self)
{
	As3List *m = NULL;
	AS3_SELF(self);
	m = DisplayObject_localMatrix((DisplayObject *)self->_o);
	return as3_copy((Matrix[]){{any_to_num(List_get(m, 0)), any_to_num(List_get(m, 1)), any_to_num(List_get(m, 2)), any_to_num(List_get(m, 3)), any_to_num(List_get(m, 4)), any_to_num(List_get(m, 5))}}, sizeof(Matrix));
	return NULL;
}

void Transform_set_matrix(Transform *self, Matrix *value)
{
	DisplayObject *_t1;
	DisplayObject *_t2;
	DisplayObject *_t3;
	Number _t4;
	AS3_SELF(self);
	AS3_NN(DisplayObject *, self->_o)->x = value->tx;
	AS3_NN(DisplayObject *, self->_o)->y = value->ty;
	_t1 = self->_o, AS3_NN(DisplayObject *, _t1)->scaleX = Math_sqrt(((value->a * value->a) + (value->b * value->b)));
	_t2 = self->_o, AS3_NN(DisplayObject *, _t2)->scaleY = Math_sqrt(((value->c * value->c) + (value->d * value->d)));
	if (((value->a * value->d) - (value->b * value->c)) < 0) {
		AS3_NN(DisplayObject *, self->_o)->scaleY = (-(AS3_NN(DisplayObject *, self->_o)->scaleY));
	}
	_t3 = self->_o, DisplayObject_set_rotation(_t3, (_t4 = ((Number)(Math_atan2(value->b, value->a) * 180) / Math_PI)));
}

ColorTransform *Transform_get_colorTransform(Transform *self)
{
	As3List *ct = NULL;
	AS3_SELF(self);
	ct = DisplayObject_ownColorTransform((DisplayObject *)self->_o);
	return as3_copy((ColorTransform[]){{any_to_num(List_get(ct, 0)), any_to_num(List_get(ct, 1)), any_to_num(List_get(ct, 2)), any_to_num(List_get(ct, 3)), any_to_num(List_get(ct, 4)), any_to_num(List_get(ct, 5)), any_to_num(List_get(ct, 6)), any_to_num(List_get(ct, 7))}}, sizeof(ColorTransform));
	return NULL;
}

void Transform_set_colorTransform(Transform *self, ColorTransform *value)
{
	AS3_SELF(self);
	DisplayObject_setOwnColorTransform((DisplayObject *)self->_o, LIST(any_num(value->redMultiplier), any_num(value->greenMultiplier), any_num(value->blueMultiplier), any_num(value->alphaMultiplier), any_num(value->redOffset), any_num(value->greenOffset), any_num(value->blueOffset), any_num(value->alphaOffset)));
}

Matrix *Transform_get_concatenatedMatrix(Transform *self)
{
	As3List *m = NULL;
	AS3_SELF(self);
	m = DisplayObject_concatenatedMatrix((DisplayObject *)self->_o);
	return as3_copy((Matrix[]){{any_to_num(List_get(m, 0)), any_to_num(List_get(m, 1)), any_to_num(List_get(m, 2)), any_to_num(List_get(m, 3)), any_to_num(List_get(m, 4)), any_to_num(List_get(m, 5))}}, sizeof(Matrix));
	return NULL;
}

ColorTransform *Transform_get_concatenatedColorTransform(Transform *self)
{
	As3List *ct = NULL;
	DisplayObject *d = NULL;
	As3List *_t1;
	AS3_SELF(self);
	ct = LIST(any_num(1), any_num(1), any_num(1), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0));
	for (d = self->_o; d != NULL; d = (DisplayObject *)DisplayObject_get_parent(d)) {
		ct = (_t1 = ct, ((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), DisplayObject_composeCT(_t1, DisplayObject_ownColorTransform((DisplayObject *)d))));
	}
	return as3_copy((ColorTransform[]){{any_to_num(List_get(ct, 0)), any_to_num(List_get(ct, 1)), any_to_num(List_get(ct, 2)), any_to_num(List_get(ct, 3)), any_to_num(List_get(ct, 4)), any_to_num(List_get(ct, 5)), any_to_num(List_get(ct, 6)), any_to_num(List_get(ct, 7))}}, sizeof(ColorTransform));
	return NULL;
}

Rectangle *Transform_get_pixelBounds(Transform *self)
{
	AS3_SELF(self);
	return DisplayObject_getBounds((DisplayObject *)self->_o, (DisplayObject *)DisplayObject_get_stage(self->_o));
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Transform_fields(Transform *self)
{
}

void Transform_static_init(void)
{
}
