/* flash/filters/BitmapFilter.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class BitmapFilter_class = {
	"BitmapFilter", NULL, (void *(*)(void))BitmapFilter_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

BitmapFilter *BitmapFilter_new(void)
{
	BitmapFilter *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &BitmapFilter_class;
	BitmapFilter_fields((BitmapFilter *)self);
	BitmapFilter_ctor(self);
	return self;
}

void BitmapFilter_ctor(BitmapFilter *self)
{
}

BitmapFilter *BitmapFilter_clone(BitmapFilter *self)
{
	AS3_SELF(self);
	return BitmapFilter_new();
	return NULL;
}

/* the filtered rectangle of source into target at destPoint (the base: a plain copy) */
void BitmapFilter_applyTo(BitmapFilter *self, BitmapData *target, BitmapData *source, Rectangle *sourceRect, Point *destPoint)
{
	AS3_SELF(self);
	BitmapData_copyPixels((BitmapData *)target, (const BitmapData *)source, (*sourceRect), (*destPoint), false);
}

/* margin in pixels the filter can paint outside the object's bounds */
int32_t BitmapFilter_padX(BitmapFilter *self)
{
	AS3_SELF(self);
	return 0;
	return 0;
}

int32_t BitmapFilter_padY(BitmapFilter *self)
{
	AS3_SELF(self);
	return 0;
	return 0;
}

/* mixes the filter's current parameters into h for DisplayObject's filter cache */
Number BitmapFilter_filterKey(BitmapFilter *self, Number h)
{
	AS3_SELF(self);
	return ((h * 0.97) + 1.0);
	return NAN;
}

/* ---- helpers for the filters --------------------------------------------------------------- */
/* a box blur of the 4 channels of `px` (w x h, ARGB), radius rx / ry, `passes` times */
void BitmapFilter_boxBlur(As3List *px, int32_t w, int32_t h, int32_t rx, int32_t ry, int32_t passes)
{
	As3List *tmp = NULL;
	int32_t p = 0;
	tmp = Vector_make(List_filled(AS3_INT(((Number)w * h)), any_num(0)), false);
	for (p = 0; p < passes; p++) {
		if (rx > 0) {
			BitmapFilter_blurLine(px, tmp, w, h, rx, true);
		}
		if (ry > 0) {
			BitmapFilter_blurLine(px, tmp, w, h, ry, false);
		}
	}
}

void BitmapFilter_blurLine(As3List *px, As3List *tmp, int32_t w, int32_t h, int32_t r, bool horizontal)
{
	int32_t lines = 0;
	int32_t len = 0;
	Number div_ = NAN;
	int32_t l = 0;
	Number sa = NAN;
	Number sr = NAN;
	Number sg = NAN;
	Number sb = NAN;
	int32_t k = 0;
	uint32_t c = 0;
	int32_t i = 0;
	uint32_t out = 0;
	uint32_t inn = 0;
	Number _t1;
	As3List *_t2;
	int32_t _t3;
	int32_t _t4;
	int32_t _t5;
	As3List *_t6;
	int32_t _t7;
	int32_t _t8;
	int32_t _t9;
	int32_t _t10;
	int32_t _t11;
	As3List *_t12;
	int32_t _t13;
	int32_t _t14;
	int32_t _t15;
	As3List *_t16;
	int32_t _t17;
	int32_t _t18;
	int32_t _t19;
	As3List *_t20;
	int32_t _t21;
	As3List *_t22;
	int32_t _t23;
	uint32_t _t24;
	lines = (horizontal ? h : w);
	len = (horizontal ? w : h);
	div_ = (((Number)2 * r) + 1);
	for (l = 0; l < lines; l++) {
		sa = 0;
		sr = 0;
		sg = 0;
		sb = 0;
		for (_t1 = (-(Number)r), k = AS3_INT(_t1), _t1; k <= r; k++) {
			c = (_t2 = px, _t5 = (_t3 = l, _t4 = AS3_INT(Math_max(0, Math_min((Number)(((int64_t)len - 1)), k))), BitmapFilter_index(_t3, _t4, w, horizontal)), AS3_UINT(any_to_num(List_get(_t2, _t5))));
			sa += AS3_SHR((int32_t)(c), 24);
			sr += ((AS3_SAR((int32_t)(c), 16)) & 255);
			sg += ((AS3_SAR((int32_t)(c), 8)) & 255);
			sb += ((int32_t)(c) & 255);
		}
		for (i = 0; i < len; i++) {
			_t6 = tmp, _t7 = BitmapFilter_index(l, i, w, horizontal), _t11 = (_t10 = (_t9 = (_t8 = (((int32_t)((uint32_t)(int32_t)(AS3_UINT(((Number)sa / div_))) << (24 & 31)))), (_t8 | (((int32_t)((uint32_t)(int32_t)(AS3_UINT(((Number)sr / div_))) << (16 & 31)))))), (_t9 | (((int32_t)((uint32_t)(int32_t)(AS3_UINT(((Number)sg / div_))) << (8 & 31)))))), (_t10 | (int32_t)(AS3_UINT(((Number)sb / div_))))), List_set(_t6, _t7, any_num(AS3_UINT(_t11)));
			out = (_t12 = px, _t15 = (_t13 = l, _t14 = AS3_INT(Math_max(0, (Number)(((int64_t)i - r)))), BitmapFilter_index(_t13, _t14, w, horizontal)), AS3_UINT(any_to_num(List_get(_t12, _t15))));
			inn = (_t16 = px, _t19 = (_t17 = l, _t18 = AS3_INT(Math_min((Number)(((int64_t)len - 1)), (Number)(((int64_t)((int64_t)i + r) + 1)))), BitmapFilter_index(_t17, _t18, w, horizontal)), AS3_UINT(any_to_num(List_get(_t16, _t19))));
			sa += ((int64_t)(AS3_SHR((int32_t)(inn), 24)) - (AS3_SHR((int32_t)(out), 24)));
			sr += ((int64_t)(((AS3_SAR((int32_t)(inn), 16)) & 255)) - (((AS3_SAR((int32_t)(out), 16)) & 255)));
			sg += ((int64_t)(((AS3_SAR((int32_t)(inn), 8)) & 255)) - (((AS3_SAR((int32_t)(out), 8)) & 255)));
			sb += ((int64_t)(((int32_t)(inn) & 255)) - (((int32_t)(out) & 255)));
		}
		for (i = 0; i < len; i++) {
			_t20 = px, _t21 = BitmapFilter_index(l, i, w, horizontal), _t24 = (_t22 = tmp, _t23 = BitmapFilter_index(l, i, w, horizontal), AS3_UINT(any_to_num(List_get(_t22, _t23)))), List_set(_t20, _t21, any_num(_t24));
		}
	}
}

int32_t BitmapFilter_index(int32_t line, int32_t i, int32_t w, bool horizontal)
{
	return AS3_INT((horizontal ? (((Number)line * w) + i) : (((Number)i * w) + line)));
	return 0;
}

As3List *BitmapFilter_read(BitmapData *source, Rectangle *r)
{
	int32_t w = 0;
	int32_t h = 0;
	As3List *px = NULL;
	int32_t y = 0;
	int32_t x = 0;
	As3List *_t1;
	Number _t2;
	uint32_t _t3;
	w = AS3_INT(r->width);
	h = AS3_INT(r->height);
	px = Vector_make(List_filled(AS3_INT(((Number)w * h)), any_num(0)), false);
	for (y = 0; y < h; y++) {
		for (x = 0; x < w; x++) {
			_t1 = px, _t2 = (((Number)y * w) + x), _t3 = BitmapData_getPixel32((BitmapData *)source, AS3_INT((r->x + x)), AS3_INT((r->y + y))), List_set(_t1, AS3_INT(_t2), any_num(_t3));
		}
	}
	return px;
	return NULL;
}

void BitmapFilter_write(BitmapData *target, As3List *px, int32_t w, int32_t h, Point *p)
{
	int32_t y = 0;
	int32_t x = 0;
	for (y = 0; y < h; y++) {
		for (x = 0; x < w; x++) {
			BitmapData_setPixel32((BitmapData *)target, AS3_INT((p->x + x)), AS3_INT((p->y + y)), AS3_UINT(any_to_num(List_get(px, AS3_INT((((Number)y * w) + x))))));
		}
	}
}

/* src over dst (both ARGB, not premultiplied) */
uint32_t BitmapFilter_over(uint32_t src, uint32_t dst)
{
	Number sa = NAN;
	Number da = NAN;
	Number oa = NAN;
	uint32_t r = 0;
	uint32_t g = 0;
	uint32_t b = 0;
	sa = ((Number)(AS3_SHR((int32_t)(src), 24)) / 255);
	da = ((Number)(AS3_SHR((int32_t)(dst), 24)) / 255);
	oa = (sa + (da * ((1 - sa))));
	if (oa <= 0) {
		return 0;
	}
	r = AS3_UINT(Math_round(((Number)((((((AS3_SAR((int32_t)(src), 16)) & 255)) * sa) + (((((AS3_SAR((int32_t)(dst), 16)) & 255)) * da) * ((1 - sa))))) / oa)));
	g = AS3_UINT(Math_round(((Number)((((((AS3_SAR((int32_t)(src), 8)) & 255)) * sa) + (((((AS3_SAR((int32_t)(dst), 8)) & 255)) * da) * ((1 - sa))))) / oa)));
	b = AS3_UINT(Math_round(((Number)((((((int32_t)(src) & 255)) * sa) + (((((int32_t)(dst) & 255)) * da) * ((1 - sa))))) / oa)));
	return AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(Math_round((oa * 255)))) << (24 & 31)))) | (((int32_t)((uint32_t)(int32_t)(r) << (16 & 31))))) | (((int32_t)((uint32_t)(int32_t)(g) << (8 & 31))))) | (int32_t)(b)));
	return 0;
}

/* the source's alpha (inverted for an inner glow), blurred, as 0..255 per pixel (gradient filters) */
As3List *BitmapFilter_alphaPlane(As3List *src, int32_t w, int32_t h, bool invert, Number blurX, Number blurY, int32_t quality)
{
	As3List *plane = NULL;
	int32_t i = 0;
	uint32_t a = 0;
	As3List *_t1;
	int32_t _t2;
	int32_t _t3;
	int32_t _t4;
	int32_t _t5;
	plane = Vector_make(List_filled(AS3_INT(((Number)w * h)), any_num(0)), false);
	for (i = 0; i < ((Number)w * h); i++) {
		a = AS3_SHR((int32_t)(AS3_UINT(any_to_num(List_get(src, i)))), 24);
		List_set(plane, i, any_num(AS3_UINT(((int32_t)((uint32_t)(AS3_INT(((invert ? (Number)(((int64_t)255 - a)) : (Number)(a))))) << (24 & 31))))));
	}
	_t1 = plane, _t2 = w, _t3 = h, _t4 = AS3_INT(((Number)blurX / 2)), _t5 = AS3_INT(((Number)blurY / 2)), BitmapFilter_boxBlur(_t1, _t2, _t3, _t4, _t5, AS3_INT(Math_max(1, quality)));
	for (i = 0; i < ((Number)w * h); i++) {
		List_set(plane, i, any_num(AS3_SHR((int32_t)(AS3_UINT(any_to_num(List_get(plane, i)))), 24)));
	}
	return plane;
	return NULL;
}

/* a plane's value at x, y (`outside` past its edges) */
uint32_t BitmapFilter_planeAt(As3List *plane, int32_t w, int32_t h, int32_t x, int32_t y, uint32_t outside)
{
	return ((((((x >= 0) && (y >= 0)) && (x < w)) && (y < h))) ? AS3_UINT(any_to_num(List_get(plane, AS3_INT((((Number)y * w) + x))))) : outside);
	return 0;
}

/* the colour of a gradient (colors, alphas 0..1, ratios 0..255) at position v (0..255), as ARGB */
uint32_t BitmapFilter_gradientAt(As3List *colors, As3List *alphas, As3List *ratios, Number v)
{
	int32_t n = 0;
	Number r0 = NAN;
	int32_t i = 0;
	Number r1 = NAN;
	Number t = NAN;
	uint32_t c0 = 0;
	uint32_t c1 = 0;
	int32_t _t1;
	int32_t _t2;
	int32_t _t3;
	n = AS3_INT(((colors == NULL) ? 0 : (Number)(List_length(AS3_NN(As3List *, colors)))));
	if (n == 0) {
		return 0;
	}
	r0 = BitmapFilter_ratio(ratios, 0, n);
	if ((n == 1) || (v <= r0)) {
		return BitmapFilter_stop(colors, alphas, 0);
	}
	for (i = 1; i < n; i++) {
		r1 = BitmapFilter_ratio(ratios, i, n);
		if (v <= r1) {
			t = ((r1 > r0) ? ((Number)((v - r0)) / ((r1 - r0))) : 1);
			c0 = BitmapFilter_stop(colors, alphas, (int32_t)(uint32_t)(((int64_t)i - 1)));
			c1 = BitmapFilter_stop(colors, alphas, i);
			return AS3_UINT((_t3 = (_t2 = (_t1 = (((int32_t)((uint32_t)(int32_t)(BitmapFilter_mix(AS3_SHR((int32_t)(c0), 24), AS3_SHR((int32_t)(c1), 24), t)) << (24 & 31)))), (_t1 | (((int32_t)((uint32_t)(int32_t)(BitmapFilter_mix(AS3_UINT(((AS3_SAR((int32_t)(c0), 16)) & 255)), AS3_UINT(((AS3_SAR((int32_t)(c1), 16)) & 255)), t)) << (16 & 31)))))), (_t2 | (((int32_t)((uint32_t)(int32_t)(BitmapFilter_mix(AS3_UINT(((AS3_SAR((int32_t)(c0), 8)) & 255)), AS3_UINT(((AS3_SAR((int32_t)(c1), 8)) & 255)), t)) << (8 & 31)))))), (_t3 | (int32_t)(BitmapFilter_mix(AS3_UINT(((int32_t)(c0) & 255)), AS3_UINT(((int32_t)(c1) & 255)), t)))));
		}
		r0 = r1;
	}
	return BitmapFilter_stop(colors, alphas, (int32_t)(uint32_t)(((int64_t)n - 1)));
	return 0;
}

Number BitmapFilter_ratio(As3List *ratios, int32_t i, int32_t n)
{
	return (((ratios != NULL) && ((int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, ratios))))) ? any_to_num(List_get(ratios, i)) : (((n > 1) ? ((Number)((Number)i * 255) / (((int64_t)n - 1))) : 0)));
	return NAN;
}

uint32_t BitmapFilter_stop(As3List *colors, As3List *alphas, int32_t i)
{
	Number a = NAN;
	int32_t _t1;
	a = (((alphas != NULL) && ((int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, alphas))))) ? any_to_num(List_get(alphas, i)) : 1);
	return AS3_UINT((_t1 = (((int32_t)((uint32_t)(int32_t)(AS3_UINT(Math_round((Math_max(0, Math_min(1, a)) * 255)))) << (24 & 31)))), (_t1 | (((int32_t)(AS3_UINT(any_to_num(List_get(colors, i)))) & 0xFFFFFF)))));
	return 0;
}

uint32_t BitmapFilter_mix(uint32_t a, uint32_t b, Number t)
{
	uint32_t _t1;
	Number _t2;
	return AS3_UINT(Math_round((_t1 = a, (_t1 + (((_t2 = (Number)(b), (_t2 - (Number)(a)))) * t)))));
	return 0;
}

/* ARGB with its alpha scaled by k (0..1) */
uint32_t BitmapFilter_fade(uint32_t c, Number k)
{
	uint32_t _t1;
	return AS3_UINT(((((int32_t)((uint32_t)(int32_t)(AS3_UINT(Math_round((_t1 = (AS3_SHR((int32_t)(c), 24)), (_t1 * Math_max(0, Math_min(1, k))))))) << (24 & 31)))) | (((int32_t)(c) & 0xFFFFFF))));
	return 0;
}

/* a gradient filter's colour g put with the source pixel s: inner tints the object (its alpha */
/* stays), outer goes under it, full over it; knockout leaves the object out */
uint32_t BitmapFilter_gradientPut(uint32_t s, uint32_t g, const char *type, bool knockout)
{
	Number sa = NAN;
	Number k = NAN;
	int32_t _t1;
	int32_t _t2;
	int32_t _t3;
	sa = ((Number)(AS3_SHR((int32_t)(s), 24)) / 255);
	if (as3_streq(type, "inner")) {
		if (knockout) {
			return BitmapFilter_fade(g, sa);
		}
		k = ((Number)(AS3_SHR((int32_t)(g), 24)) / 255);
		return AS3_UINT((_t3 = (_t2 = (_t1 = (((int32_t)(s) & (int32_t)(0xFF000000u))), (_t1 | (((int32_t)((uint32_t)(int32_t)(BitmapFilter_mix(AS3_UINT(((AS3_SAR((int32_t)(s), 16)) & 255)), AS3_UINT(((AS3_SAR((int32_t)(g), 16)) & 255)), k)) << (16 & 31)))))), (_t2 | (((int32_t)((uint32_t)(int32_t)(BitmapFilter_mix(AS3_UINT(((AS3_SAR((int32_t)(s), 8)) & 255)), AS3_UINT(((AS3_SAR((int32_t)(g), 8)) & 255)), k)) << (8 & 31)))))), (_t3 | (int32_t)(BitmapFilter_mix(AS3_UINT(((int32_t)(s) & 255)), AS3_UINT(((int32_t)(g) & 255)), k)))));
	}
	if (as3_streq(type, "outer")) {
		return (knockout ? BitmapFilter_fade(g, (1 - sa)) : BitmapFilter_over(s, g));
	}
	return (knockout ? g : BitmapFilter_over(g, s));
	return 0;
}

/* a shadow / glow: the source's alpha, blurred, in one colour, `dx` `dy` away, under the source */
void BitmapFilter_shadow(BitmapData *target, BitmapData *source, Rectangle *r, Point *p, uint32_t color, Number alpha, Number blurX, Number blurY, Number strength, int32_t quality, Number dx, Number dy, bool inner, bool knockout, bool hideObject)
{
	FilterNative_shadow(target, (const BitmapData *)source, (*r), (*p), color, alpha, blurX, blurY, strength, quality, dx, dy, inner, knockout, hideObject);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void BitmapFilter_fields(BitmapFilter *self)
{
}

void BitmapFilter_static_init(void)
{
}
