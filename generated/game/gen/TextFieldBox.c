/* flash/text/TextFieldBox.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class TextFieldBox_class = {
	"TextFieldBox", NULL, (void *(*)(void))TextFieldBox_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

TextFieldBox *TextFieldBox_new(void)
{
	TextFieldBox *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &TextFieldBox_class;
	TextFieldBox_fields((TextFieldBox *)self);
	TextFieldBox_ctor(self);
	return self;
}

void TextFieldBox_ctor(TextFieldBox *self)
{
}

/* an axis-aligned box of the field (background, border) into the target */
void TextFieldBox_fill(BitmapData *target, Matrix *m, ColorTransform *ct, Number x, Number y, Number w, Number h, uint32_t color)
{
	Number x0 = NAN;
	Number y0_ = NAN;
	Number x1 = NAN;
	Number y1_ = NAN;
	Number rm = NAN;
	Number gm = NAN;
	Number bm = NAN;
	Number am = NAN;
	Number ro = NAN;
	Number go = NAN;
	Number bo = NAN;
	Number ao = NAN;
	int32_t r = 0;
	int32_t g = 0;
	int32_t b = 0;
	int32_t a = 0;
	int32_t left = 0;
	int32_t top = 0;
	int32_t right = 0;
	int32_t bottom = 0;
	uint32_t argb = 0;
	int32_t py = 0;
	int32_t px = 0;
	Rectangle _t1;
	int32_t _t2;
	int32_t _t3;
	uint32_t _t4;
	x0 = (((m->a * x) + (m->c * y)) + m->tx);
	y0_ = (((m->b * x) + (m->d * y)) + m->ty);
	x1 = (((m->a * ((x + w))) + (m->c * ((y + h)))) + m->tx);
	y1_ = (((m->b * ((x + w))) + (m->d * ((y + h)))) + m->ty);
	rm = ((ct != NULL) ? ct->redMultiplier : 1);
	gm = ((ct != NULL) ? ct->greenMultiplier : 1);
	bm = ((ct != NULL) ? ct->blueMultiplier : 1);
	am = ((ct != NULL) ? ct->alphaMultiplier : 1);
	ro = ((ct != NULL) ? ct->redOffset : 0);
	go = ((ct != NULL) ? ct->greenOffset : 0);
	bo = ((ct != NULL) ? ct->blueOffset : 0);
	ao = ((ct != NULL) ? ct->alphaOffset : 0);
	r = AS3_INT(Math_max(0, Math_min(255, (((((AS3_SAR((int32_t)(color), 16)) & 255)) * rm) + ro))));
	g = AS3_INT(Math_max(0, Math_min(255, (((((AS3_SAR((int32_t)(color), 8)) & 255)) * gm) + go))));
	b = AS3_INT(Math_max(0, Math_min(255, (((((int32_t)(color) & 255)) * bm) + bo))));
	a = AS3_INT(Math_max(0, Math_min(255, ((255 * am) + ao))));
	if (a == 0) {
		return;
	}
	left = AS3_INT(Math_round(Math_min(x0, x1)));
	top = AS3_INT(Math_round(Math_min(y0_, y1_)));
	right = AS3_INT(Math_round(Math_max(x0, x1)));
	bottom = AS3_INT(Math_round(Math_max(y0_, y1_)));
	argb = AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(a)) << (24 & 31)))) | (((int32_t)((uint32_t)r << (16 & 31))))) | (((int32_t)((uint32_t)g << (8 & 31))))) | b));
	if (a == 255) {
		_t1 = (*Rectangle_alloc(left, top, (Number)(((int64_t)right - left)), (Number)(((int64_t)bottom - top)))), BitmapData_fillRect((BitmapData *)target, _t1, argb);
		return;
	}
	for (py = top; py < bottom; py++) {
		for (px = left; px < right; px++) {
			_t2 = px, _t3 = py, BitmapData_setPixel32((BitmapData *)target, _t2, _t3, (_t4 = argb, TextFieldBox_blend(_t4, BitmapData_getPixel32((BitmapData *)target, px, py))));
		}
	}
}

uint32_t TextFieldBox_blend(uint32_t src, uint32_t dst)
{
	Number sa = NAN;
	Number da = NAN;
	Number oa = NAN;
	int32_t r = 0;
	int32_t g = 0;
	int32_t b = 0;
	sa = ((Number)(AS3_SHR((int32_t)(src), 24)) / 255);
	da = ((Number)(AS3_SHR((int32_t)(dst), 24)) / 255);
	oa = (sa + (da * ((1 - sa))));
	if (oa <= 0) {
		return 0;
	}
	r = AS3_INT(Math_round(((Number)((((((AS3_SAR((int32_t)(src), 16)) & 255)) * sa) + (((((AS3_SAR((int32_t)(dst), 16)) & 255)) * da) * ((1 - sa))))) / oa)));
	g = AS3_INT(Math_round(((Number)((((((AS3_SAR((int32_t)(src), 8)) & 255)) * sa) + (((((AS3_SAR((int32_t)(dst), 8)) & 255)) * da) * ((1 - sa))))) / oa)));
	b = AS3_INT(Math_round(((Number)((((((int32_t)(src) & 255)) * sa) + (((((int32_t)(dst) & 255)) * da) * ((1 - sa))))) / oa)));
	return AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(Math_round((oa * 255)))) << (24 & 31)))) | (((int32_t)((uint32_t)r << (16 & 31))))) | (((int32_t)((uint32_t)g << (8 & 31))))) | b));
	return 0;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void TextFieldBox_fields(TextFieldBox *self)
{
}

void TextFieldBox_static_init(void)
{
}
