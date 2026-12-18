/* flash/display/Graphics.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */

As3List *Graphics__scratchPts;
Rectangle *Graphics__scratchRect;
int32_t Graphics_STROKE_RUNS = 512;

static const As3GcRef Graphics_gcRefs[] = {
	{(uint16_t)offsetof(Graphics, _paths), 0},
	{(uint16_t)offsetof(Graphics, _fill), 0},
	{(uint16_t)offsetof(Graphics, _line), 0},
	{(uint16_t)offsetof(Graphics, _points), 0},
	{(uint16_t)offsetof(Graphics, _freePaths), 0},
	{(uint16_t)offsetof(Graphics, _freePoints), 0},
	{(uint16_t)offsetof(Graphics, _boundsKept), 0},
};
const As3Class Graphics_class = {
	"Graphics", NULL, (void *(*)(void))Graphics_new,
	.gcRefs = Graphics_gcRefs,
	.gcRefCount = 7,
};

Graphics *Graphics_new(void)
{
	if (!Graphics_inited)
		Graphics_static_init();
	Graphics *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Graphics_class;
	Graphics_fields((Graphics *)self);
	Graphics_ctor(self);
	return self;
}

void Graphics_ctor(Graphics *self)
{
}

/* the content as a number: changes when a path is added or changed, and when a bitmap fill's */
/* pixels change (DisplayObject.drawContent keeps the rasterized shape while this stays the same) */
int32_t Graphics_contentKey(Graphics *self)
{
	int32_t k = 0;
	int32_t p = 0;
	As3List *fill = NULL;
	Number _t1;
	Number _t2;
	AS3_SELF(self);
	k = self->_version;
	for (p = 0; (int64_t)p < (int64_t)(List_length(AS3_NN(As3List *, self->_paths))); p++) {
		fill = ((As3List *)any_to_obj(dyn_index_in(&Graphics_class, List_get(self->_paths, p), any_num(0))));
		if ((fill != NULL) && as3_streq(any_to_str(List_get(fill, 0)), "bitmap")) {
			k = AS3_INT((_t1 = ((Number)k * 31), (_t1 + NativePicture_gen(((const BitmapData *)List_getObj(fill, 1))))));
		}
	}
	if ((self->_fill != NULL) && as3_streq(any_to_str(List_get(self->_fill, 0)), "bitmap")) {
		k = AS3_INT((_t2 = ((Number)k * 31), (_t2 + NativePicture_gen(((const BitmapData *)List_getObj(self->_fill, 1))))));
	}
	return k;
	return 0;
}

/* is anything drawn (DisplayObject.pixelContent)? */
bool Graphics_hasPaths(Graphics *self)
{
	AS3_SELF(self);
	return (((int64_t)(List_length(AS3_NN(As3List *, self->_paths))) > (int64_t)0) || ((int64_t)(List_length(AS3_NN(As3List *, self->_points))) > (int64_t)0));
	return false;
}

void Graphics_clear(Graphics *self)
{
	int32_t i = 0;
	As3List *p = NULL;
	As3List *pts = NULL;
	AS3_SELF(self);
	self->_version++;
	if ((int64_t)(List_length(AS3_NN(As3List *, self->_paths))) > (int64_t)0) {
		if (self->_freePaths == NULL) {
			AS3_STORE_FIELD(As3List *, self, self->_freePaths, List_new());
		}
		if (self->_freePoints == NULL) {
			AS3_STORE_FIELD(As3List *, self, self->_freePoints, List_new());
		}
		for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, self->_paths))); i++) {
			p = ((As3List *)List_getObj(self->_paths, i));
			pts = ((As3List *)List_getObj(p, 2));
			List_setLength(pts, 0, ANY_UNDEF);
			List_push(AS3_NN(As3List *, self->_freePoints), any_obj(pts));
			List_set(p, 0, any_obj(NULL));
			List_set(p, 1, any_obj(NULL));
			List_set(p, 2, any_obj(NULL));
			List_push(AS3_NN(As3List *, self->_freePaths), any_obj(p));
		}
		List_setLength(self->_paths, 0, ANY_UNDEF);
	}
	AS3_STORE_FIELD(As3List *, self, self->_fill, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_line, NULL);
	List_setLength(self->_points, 0, ANY_UNDEF);
	self->_x = (self->_y = 0);
}

As3List *Graphics_takePath(Graphics *self)
{
	AS3_SELF(self);
	return ((As3List *)any_to_obj((((self->_freePaths != NULL) && ((int64_t)(List_length(AS3_NN(As3List *, self->_freePaths))) > (int64_t)0)) ? List_pop(AS3_NN(As3List *, self->_freePaths)) : any_obj(LIST(any_obj(NULL), any_obj(NULL), any_obj(NULL))))));
	return NULL;
}

As3List *Graphics_takePoints(Graphics *self)
{
	As3List *pts = NULL;
	AS3_SELF(self);
	pts = ((As3List *)any_to_obj((((self->_freePoints != NULL) && ((int64_t)(List_length(AS3_NN(As3List *, self->_freePoints))) > (int64_t)0)) ? List_pop(AS3_NN(As3List *, self->_freePoints)) : any_obj(List_new()))));
	List_setLength(pts, 0, ANY_UNDEF);
	return pts;
	return NULL;
}

void Graphics_flush(Graphics *self)
{
	As3List *entry = NULL;
	AS3_SELF(self);
	if ((int64_t)(List_length(AS3_NN(As3List *, self->_points))) > (int64_t)2) {
		entry = Graphics_takePath((Graphics *)self);
		List_set(entry, 0, any_obj(self->_fill));
		List_set(entry, 1, any_obj(self->_line));
		List_set(entry, 2, any_obj(self->_points));
		List_push(AS3_NN(As3List *, self->_paths), any_obj(entry));
		AS3_STORE_FIELD(As3List *, self, self->_points, Graphics_takePoints((Graphics *)self));
	} else if ((int64_t)(List_length(AS3_NN(As3List *, self->_points))) > (int64_t)0) {
		List_setLength(self->_points, 0, ANY_UNDEF);
	}
}

void Graphics_start(Graphics *self)
{
	AS3_SELF(self);
	if ((int64_t)(List_length(AS3_NN(As3List *, self->_points))) == (int64_t)0) {
		List_pushAll(AS3_NN(As3List *, self->_points), 2, (Any[]){any_num(self->_x), any_num(self->_y)});
	}
}

void Graphics_beginFill(Graphics *self, uint32_t color, Number alpha)
{
	AS3_SELF(self);
	self->_version++;
	Graphics_flush((Graphics *)self);
	AS3_STORE_FIELD(As3List *, self, self->_fill, LIST(any_str("solid"), any_num(((int32_t)(color) & 0xFFFFFF)), any_num(alpha)));
}

void Graphics_beginGradientFill(Graphics *self, const char *type, As3List *colors, As3List *alphas, As3List *ratios, Matrix *matrix, const char *spreadMethod, const char *interpolationMethod, Number focalPointRatio)
{
	As3List *m = NULL;
	AS3_SELF(self);
	self->_version++;
	Graphics_flush((Graphics *)self);
	m = ((matrix == NULL) ? LIST(any_num(1), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0)) : LIST(any_num(matrix->a), any_num(matrix->b), any_num(matrix->c), any_num(matrix->d), any_num(matrix->tx), any_num(matrix->ty)));
	AS3_STORE_FIELD(As3List *, self, self->_fill, LIST(any_str((as3_streq(type, "radial") ? "radial" : "linear")), any_obj(colors), any_obj(alphas), any_obj(ratios), any_obj(m)));
}

void Graphics_beginBitmapFill(Graphics *self, BitmapData *bitmap, Matrix *matrix, bool repeat, bool smooth)
{
	AS3_SELF(self);
	self->_version++;
	Graphics_flush((Graphics *)self);
	AS3_STORE_FIELD(As3List *, self, self->_fill, LIST(any_str("bitmap"), any_obj(bitmap), any_obj(((matrix == NULL) ? LIST(any_num(1), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0)) : LIST(any_num(matrix->a), any_num(matrix->b), any_num(matrix->c), any_num(matrix->d), any_num(matrix->tx), any_num(matrix->ty)))), any_bool(repeat)));
}

void Graphics_endFill(Graphics *self)
{
	AS3_SELF(self);
	self->_version++;
	if (((int64_t)(List_length(AS3_NN(As3List *, self->_points))) > (int64_t)0) && ((!any_eq(List_get(self->_points, 0), any_num(self->_x)) || !any_eq(List_get(self->_points, 1), any_num(self->_y))))) {
		List_pushAll(AS3_NN(As3List *, self->_points), 2, (Any[]){any_num(self->_x), any_num(self->_y)});
	}
	Graphics_flush((Graphics *)self);
	AS3_STORE_FIELD(As3List *, self, self->_fill, NULL);
}

void Graphics_lineStyle(Graphics *self, Number thickness, uint32_t color, Number alpha, bool pixelHinting, const char *scaleMode, const char *caps, const char *joints, Number miterLimit)
{
	Any _t1;
	AS3_SELF(self);
	self->_version++;
	Graphics_flush((Graphics *)self);
	AS3_STORE_FIELD(As3List *, self, self->_line, (isnan((Number)thickness) ? NULL : (_t1 = any_num(Math_max(1, thickness)), LIST(_t1, any_num(((int32_t)(color) & 0xFFFFFF)), any_num(alpha)))));
}

void Graphics_lineGradientStyle(Graphics *self, const char *type, As3List *colors, As3List *alphas, As3List *ratios, Matrix *matrix, const char *spreadMethod, const char *interpolationMethod, Number focalPointRatio)
{
	Any _t1;
	Any _t2;
	AS3_SELF(self);
	self->_version++;
	if ((self->_line != NULL) && ((int64_t)(List_length(AS3_NN(As3List *, colors))) > (int64_t)0)) {
		AS3_STORE_FIELD(As3List *, self, self->_line, (_t1 = List_get(self->_line, 0), _t2 = any_num(((int32_t)(AS3_UINT(any_to_num(List_get(colors, 0)))) & 0xFFFFFF)), LIST(_t1, _t2, any_num(any_to_num(List_get(alphas, 0))))));
	}
}

void Graphics_moveTo(Graphics *self, Number x, Number y)
{
	AS3_SELF(self);
	self->_version++;
	if ((int64_t)(List_length(AS3_NN(As3List *, self->_points))) > (int64_t)0) {
		List_pushAll(AS3_NN(As3List *, self->_points), 2, (Any[]){any_num(NAN), any_num(NAN)});
	}
	self->_x = x;
	self->_y = y;
	List_pushAll(AS3_NN(As3List *, self->_points), 2, (Any[]){any_num(x), any_num(y)});
}

void Graphics_lineTo(Graphics *self, Number x, Number y)
{
	AS3_SELF(self);
	self->_version++;
	Graphics_start((Graphics *)self);
	List_pushAll(AS3_NN(As3List *, self->_points), 2, (Any[]){any_num(x), any_num(y)});
	self->_x = x;
	self->_y = y;
}

void Graphics_curveTo(Graphics *self, Number controlX, Number controlY, Number anchorX, Number anchorY)
{
	Number x0 = NAN;
	Number y0_ = NAN;
	int32_t i = 0;
	Number t = NAN;
	Number u = NAN;
	AS3_SELF(self);
	self->_version++;
	Graphics_start((Graphics *)self);
	x0 = self->_x;
	y0_ = self->_y;
	for (i = 1; i <= 8; i++) {
		t = ((Number)i / 8);
		u = (1 - t);
		List_pushAll(AS3_NN(As3List *, self->_points), 2, (Any[]){any_num(((((u * u) * x0) + (((2 * u) * t) * controlX)) + ((t * t) * anchorX))), any_num(((((u * u) * y0_) + (((2 * u) * t) * controlY)) + ((t * t) * anchorY)))});
	}
	self->_x = anchorX;
	self->_y = anchorY;
}

void Graphics_cubicCurveTo(Graphics *self, Number c1x, Number c1y, Number c2x, Number c2y, Number ax, Number ay)
{
	Number x0 = NAN;
	Number y0_ = NAN;
	int32_t i = 0;
	Number t = NAN;
	Number u = NAN;
	AS3_SELF(self);
	self->_version++;
	Graphics_start((Graphics *)self);
	x0 = self->_x;
	y0_ = self->_y;
	for (i = 1; i <= 8; i++) {
		t = ((Number)i / 8);
		u = (1 - t);
		List_pushAll(AS3_NN(As3List *, self->_points), 2, (Any[]){any_num(((((((u * u) * u) * x0) + ((((3 * u) * u) * t) * c1x)) + ((((3 * u) * t) * t) * c2x)) + (((t * t) * t) * ax))), any_num(((((((u * u) * u) * y0_) + ((((3 * u) * u) * t) * c1y)) + ((((3 * u) * t) * t) * c2y)) + (((t * t) * t) * ay)))});
	}
	self->_x = ax;
	self->_y = ay;
}

void Graphics_drawRect(Graphics *self, Number x, Number y, Number width, Number height)
{
	AS3_SELF(self);
	self->_version++;
	Graphics_moveTo((Graphics *)self, x, y);
	Graphics_lineTo((Graphics *)self, (x + width), y);
	Graphics_lineTo((Graphics *)self, (x + width), (y + height));
	Graphics_lineTo((Graphics *)self, x, (y + height));
	Graphics_lineTo((Graphics *)self, x, y);
}

void Graphics_drawRoundRect(Graphics *self, Number x, Number y, Number width, Number height, Number ellipseWidth, Number ellipseHeight)
{
	Number rx = NAN;
	Number ry = NAN;
	AS3_SELF(self);
	self->_version++;
	if (isnan((Number)ellipseHeight)) {
		ellipseHeight = ellipseWidth;
	}
	rx = Math_min(((Number)width / 2), ((Number)ellipseWidth / 2));
	ry = Math_min(((Number)height / 2), ((Number)ellipseHeight / 2));
	if ((rx <= 0) || (ry <= 0)) {
		Graphics_drawRect((Graphics *)self, x, y, width, height);
		return;
	}
	Graphics_moveTo((Graphics *)self, (x + rx), y);
	Graphics_lineTo((Graphics *)self, ((x + width) - rx), y);
	Graphics_curveTo((Graphics *)self, (x + width), y, (x + width), (y + ry));
	Graphics_lineTo((Graphics *)self, (x + width), ((y + height) - ry));
	Graphics_curveTo((Graphics *)self, (x + width), (y + height), ((x + width) - rx), (y + height));
	Graphics_lineTo((Graphics *)self, (x + rx), (y + height));
	Graphics_curveTo((Graphics *)self, x, (y + height), x, ((y + height) - ry));
	Graphics_lineTo((Graphics *)self, x, (y + ry));
	Graphics_curveTo((Graphics *)self, x, y, (x + rx), y);
}

void Graphics_drawCircle(Graphics *self, Number x, Number y, Number radius)
{
	AS3_SELF(self);
	self->_version++;
	Graphics_drawEllipse((Graphics *)self, (x - radius), (y - radius), (radius * 2), (radius * 2));
}

void Graphics_drawEllipse(Graphics *self, Number x, Number y, Number width, Number height)
{
	Number cx = NAN;
	Number cy = NAN;
	Number rx = NAN;
	Number ry = NAN;
	int32_t n = 0;
	int32_t i = 0;
	Number a = NAN;
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	Number _t5;
	AS3_SELF(self);
	self->_version++;
	cx = (x + ((Number)width / 2));
	cy = (y + ((Number)height / 2));
	rx = ((Number)width / 2);
	ry = ((Number)height / 2);
	n = AS3_INT(Math_max(16, Math_min(64, AS3_INT(((Number)((rx + ry)) / 2)))));
	Graphics_moveTo((Graphics *)self, (cx + rx), cy);
	for (i = 1; i <= n; i++) {
		a = ((Number)(((Number)i * 2) * Math_PI) / n);
		_t3 = (_t1 = cx, (_t1 + (_t2 = rx, (_t2 * cos(a))))), Graphics_lineTo((Graphics *)self, _t3, (_t4 = cy, (_t4 + (_t5 = ry, (_t5 * sin(a))))));
	}
}

/* flash.display.GraphicsPathCommand: a path as commands and the numbers they take */
void Graphics_drawPath(Graphics *self, As3List *commands, As3List *data, const char *winding)
{
	int32_t i = 0;
	int32_t d = 0;
	int32_t command = 0;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	if ((commands == NULL) || (data == NULL)) {
		return;
	}
	i = 0;
	d = 0;
	while ((int64_t)i < (int64_t)(AS3_NN(As3List *, commands)->length)) {
		command = (_t1 = commands, _t2 = i++, AS3_INT(any_to_num(List_get(_t1, _t2))));
		if (command == GraphicsPathCommand_MOVE_TO) {
			Graphics_moveTo((Graphics *)self, any_to_num(List_get(data, d)), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 1)))));
			d += 2;
		} else if (command == GraphicsPathCommand_LINE_TO) {
			Graphics_lineTo((Graphics *)self, any_to_num(List_get(data, d)), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 1)))));
			d += 2;
		} else if (command == GraphicsPathCommand_CURVE_TO) {
			Graphics_curveTo((Graphics *)self, any_to_num(List_get(data, d)), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 1)))), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 2)))), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 3)))));
			d += 4;
		} else if (command == GraphicsPathCommand_WIDE_MOVE_TO) {
			/* a WIDE_* command has four numbers: x and y as 32-bit fixed, then the real x and y */
			Graphics_moveTo((Graphics *)self, any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 2)))), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 3)))));
			d += 4;
		} else if (command == GraphicsPathCommand_WIDE_LINE_TO) {
			Graphics_lineTo((Graphics *)self, any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 2)))), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 3)))));
			d += 4;
		} else if (command == 6) {
			/* CUBIC_CURVE_TO (Flash Player 11): six numbers; left unread, every later point was off */
			Graphics_cubicCurveTo((Graphics *)self, any_to_num(List_get(data, d)), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 1)))), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 2)))), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 3)))), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 4)))), any_to_num(List_get(data, (int32_t)(uint32_t)(((int64_t)d + 5)))));
			d += 6;
		}
	}
}

/* triangles, each a closed path of its own (so two that overlap do not cut each other out), */
/* filled with the current fill and outlined with the current line. With uvtData and a bitmap fill, */
/* each triangle maps its corners' u, v (0..1 across the bitmap) to its corners on screen. */
/* ADAPTATION: the t of uvtData (perspective) is read but not used: a triangle's texture is affine. */
void Graphics_drawTriangles(Graphics *self, As3List *vertices, As3List *indices, As3List *uvtData, const char *culling)
{
	int32_t count = 0;
	int32_t stride = 0;
	int32_t corners = 0;
	bool bitmap = false;
	int32_t t = 0;
	int32_t i0 = 0;
	int32_t i1 = 0;
	int32_t i2 = 0;
	Number x0 = NAN;
	Number y0_ = NAN;
	Number x1 = NAN;
	Number y1_ = NAN;
	Number x2 = NAN;
	Number y2 = NAN;
	Number cross = NAN;
	As3List *fill = NULL;
	As3List *entry = NULL;
	As3List *pts = NULL;
	AS3_SELF(self);
	if (vertices == NULL) {
		return;
	}
	self->_version++;
	Graphics_flush((Graphics *)self);
	count = AS3_INT(((indices != NULL) ? (Number)(AS3_NN(As3List *, indices)->length) : AS3_INT(((Number)(AS3_NN(As3List *, vertices)->length) / 2))));
	stride = 0;
	if ((uvtData != NULL) && ((int64_t)(AS3_NN(As3List *, vertices)->length) >= (int64_t)2)) {
		corners = AS3_INT(((Number)(AS3_NN(As3List *, vertices)->length) / 2));
		stride = ((AS3_NN(As3List *, uvtData)->length >= ((Number)corners * 3)) ? 3 : ((AS3_NN(As3List *, uvtData)->length >= ((Number)corners * 2)) ? 2 : 0));
	}
	bitmap = ((self->_fill != NULL) && as3_streq(any_to_str(List_get(self->_fill, 0)), "bitmap"));
	for (t = 0; ((int64_t)t + 2) < count; t += 3) {
		i0 = ((indices != NULL) ? AS3_INT(any_to_num(List_get(indices, t))) : t);
		i1 = AS3_INT(((indices != NULL) ? AS3_INT(any_to_num(List_get(indices, (int32_t)(uint32_t)(((int64_t)t + 1))))) : (Number)(((int64_t)t + 1))));
		i2 = AS3_INT(((indices != NULL) ? AS3_INT(any_to_num(List_get(indices, (int32_t)(uint32_t)(((int64_t)t + 2))))) : (Number)(((int64_t)t + 2))));
		if ((((((i0 < 0) || (i1 < 0)) || (i2 < 0)) || (((((Number)i0 * 2) + 1)) >= AS3_NN(As3List *, vertices)->length)) || (((((Number)i1 * 2) + 1)) >= AS3_NN(As3List *, vertices)->length)) || (((((Number)i2 * 2) + 1)) >= AS3_NN(As3List *, vertices)->length)) {
			continue;
		}
		x0 = any_to_num(List_get(vertices, AS3_INT(((Number)i0 * 2))));
		y0_ = any_to_num(List_get(vertices, AS3_INT((((Number)i0 * 2) + 1))));
		x1 = any_to_num(List_get(vertices, AS3_INT(((Number)i1 * 2))));
		y1_ = any_to_num(List_get(vertices, AS3_INT((((Number)i1 * 2) + 1))));
		x2 = any_to_num(List_get(vertices, AS3_INT(((Number)i2 * 2))));
		y2 = any_to_num(List_get(vertices, AS3_INT((((Number)i2 * 2) + 1))));
		/* positive = clockwise on screen (y grows downward) */
		cross = ((((x1 - x0)) * ((y2 - y0_))) - (((y1_ - y0_)) * ((x2 - x0))));
		if (((as3_streq(culling, "positive") && (cross > 0))) || ((as3_streq(culling, "negative") && (cross < 0)))) {
			continue;
		}
		fill = self->_fill;
		if (bitmap && (stride > 0)) {
			fill = Graphics_uvFill(self->_fill, uvtData, stride, i0, i1, i2, x0, y0_, x1, y1_, x2, y2);
		}
		entry = Graphics_takePath((Graphics *)self);
		pts = Graphics_takePoints((Graphics *)self);
		List_pushAll(AS3_NN(As3List *, pts), 8, (Any[]){any_num(x0), any_num(y0_), any_num(x1), any_num(y1_), any_num(x2), any_num(y2), any_num(x0), any_num(y0_)});
		List_set(entry, 0, any_obj(fill));
		List_set(entry, 1, any_obj(self->_line));
		List_set(entry, 2, any_obj(pts));
		List_push(AS3_NN(As3List *, self->_paths), any_obj(entry));
	}
}

/* a bitmap fill whose matrix takes the triangle's u, v corners (in bitmap pixels) to its screen corners */
As3List *Graphics_uvFill(As3List *fill, As3List *uvt, int32_t stride, int32_t i0, int32_t i1, int32_t i2, Number x0, Number y0_, Number x1, Number y1_, Number x2, Number y2)
{
	BitmapData *bd = NULL;
	Number w = NAN;
	Number h = NAN;
	Number u0 = NAN;
	Number v0 = NAN;
	Number u1 = NAN;
	Number v1 = NAN;
	Number u2 = NAN;
	Number v2 = NAN;
	Number du1x = NAN;
	Number du1y = NAN;
	Number du2x = NAN;
	Number du2y = NAN;
	Number det = NAN;
	Number dq1x = NAN;
	Number dq1y = NAN;
	Number dq2x = NAN;
	Number dq2y = NAN;
	Number a = NAN;
	Number c = NAN;
	Number b = NAN;
	Number d = NAN;
	bd = ((BitmapData *)List_getObj(fill, 1));
	w = bd->width;
	h = bd->height;
	if ((((((Number)i0 * stride) + 1) >= AS3_NN(As3List *, uvt)->length) || ((((Number)i1 * stride) + 1) >= AS3_NN(As3List *, uvt)->length)) || ((((Number)i2 * stride) + 1) >= AS3_NN(As3List *, uvt)->length)) {
		return fill;
	}
	u0 = (any_to_num(List_get(uvt, AS3_INT(((Number)i0 * stride)))) * w);
	v0 = (any_to_num(List_get(uvt, AS3_INT((((Number)i0 * stride) + 1)))) * h);
	u1 = (any_to_num(List_get(uvt, AS3_INT(((Number)i1 * stride)))) * w);
	v1 = (any_to_num(List_get(uvt, AS3_INT((((Number)i1 * stride) + 1)))) * h);
	u2 = (any_to_num(List_get(uvt, AS3_INT(((Number)i2 * stride)))) * w);
	v2 = (any_to_num(List_get(uvt, AS3_INT((((Number)i2 * stride) + 1)))) * h);
	du1x = (u1 - u0);
	du1y = (v1 - v0);
	du2x = (u2 - u0);
	du2y = (v2 - v0);
	det = ((du1x * du2y) - (du2x * du1y));
	if ((det == 0) || isnan((Number)det)) {
		return fill;
	}
	dq1x = (x1 - x0);
	dq1y = (y1_ - y0_);
	dq2x = (x2 - x0);
	dq2y = (y2 - y0_);
	a = ((Number)(((dq1x * du2y) - (dq2x * du1y))) / det);
	c = ((Number)(((dq2x * du1x) - (dq1x * du2x))) / det);
	b = ((Number)(((dq1y * du2y) - (dq2y * du1y))) / det);
	d = ((Number)(((dq2y * du1x) - (dq1y * du2x))) / det);
	return LIST(any_str("bitmap"), any_obj(bd), any_obj(LIST(any_num(a), any_num(b), any_num(c), any_num(d), any_num(((x0 - (a * u0)) - (c * v0))), any_num(((y0_ - (b * u0)) - (d * v0))))), List_get(fill, 3));
	return NULL;
}

/* fills, strokes and paths in one call (the items of a GraphicsPath drawing) */
void Graphics_drawGraphicsData(Graphics *self, As3List *graphicsData)
{
	int32_t i = 0;
	Any item = ANY_NULL;
	GraphicsSolidFill *fill = NULL;
	GraphicsBitmapFill *bitmapFill = NULL;
	GraphicsStroke *stroke = NULL;
	uint32_t color = 0;
	Number alpha = NAN;
	GraphicsPath *path = NULL;
	GraphicsTrianglePath *tri = NULL;
	AS3_SELF(self);
	if (graphicsData == NULL) {
		return;
	}
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, graphicsData)->length); i++) {
		item = any_obj(((void *)List_getObj(graphicsData, i)));
		if (as3_is(any_to_inst(item), &GraphicsSolidFill_class)) {
			fill = AS3_AS(any_to_inst(item), GraphicsSolidFill);
			Graphics_beginFill((Graphics *)self, AS3_NN(GraphicsSolidFill *, fill)->color, AS3_NN(GraphicsSolidFill *, fill)->alpha);
		} else if (as3_is(any_to_inst(item), &GraphicsBitmapFill_class)) {
			bitmapFill = AS3_AS(any_to_inst(item), GraphicsBitmapFill);
			Graphics_beginBitmapFill((Graphics *)self, AS3_NN(GraphicsBitmapFill *, bitmapFill)->bitmapData, AS3_NN(GraphicsBitmapFill *, bitmapFill)->matrix, AS3_NN(GraphicsBitmapFill *, bitmapFill)->repeat, AS3_NN(GraphicsBitmapFill *, bitmapFill)->smooth);
		} else if (as3_is(any_to_inst(item), &GraphicsEndFill_class)) {
			Graphics_endFill((Graphics *)self);
		} else if (as3_is(any_to_inst(item), &GraphicsStroke_class)) {
			stroke = AS3_AS(any_to_inst(item), GraphicsStroke);
			color = 0;
			alpha = 1;
			if (as3_is(AS3_NN(GraphicsStroke *, stroke)->fill, &GraphicsSolidFill_class)) {
				color = AS3_NN(GraphicsSolidFill *, (AS3_AS(AS3_NN(GraphicsStroke *, stroke)->fill, GraphicsSolidFill)))->color;
				alpha = AS3_NN(GraphicsSolidFill *, (AS3_AS(AS3_NN(GraphicsStroke *, stroke)->fill, GraphicsSolidFill)))->alpha;
			}
			Graphics_lineStyle((Graphics *)self, AS3_NN(GraphicsStroke *, stroke)->thickness, color, alpha, AS3_NN(GraphicsStroke *, stroke)->pixelHinting, AS3_NN(GraphicsStroke *, stroke)->scaleMode, AS3_NN(GraphicsStroke *, stroke)->caps, AS3_NN(GraphicsStroke *, stroke)->joints, AS3_NN(GraphicsStroke *, stroke)->miterLimit);
		} else if (as3_is(any_to_inst(item), &GraphicsPath_class)) {
			path = AS3_AS(any_to_inst(item), GraphicsPath);
			Graphics_drawPath((Graphics *)self, AS3_NN(GraphicsPath *, path)->commands, AS3_NN(GraphicsPath *, path)->data, AS3_NN(GraphicsPath *, path)->winding);
		} else if (as3_is(any_to_inst(item), &GraphicsTrianglePath_class)) {
			tri = AS3_AS(any_to_inst(item), GraphicsTrianglePath);
			Graphics_drawTriangles((Graphics *)self, AS3_NN(GraphicsTrianglePath *, tri)->vertices, AS3_NN(GraphicsTrianglePath *, tri)->indices, AS3_NN(GraphicsTrianglePath *, tri)->uvtData, AS3_NN(GraphicsTrianglePath *, tri)->culling);
		}
	}
}

void Graphics_copyFrom(Graphics *self, Graphics *source)
{
	int32_t i = 0;
	As3List *p = NULL;
	As3List *srcPts = NULL;
	As3List *pts = NULL;
	int32_t j = 0;
	As3List *entry = NULL;
	AS3_SELF(self);
	if (source == self) {
		return;
	}
	Graphics_clear((Graphics *)self);
	/* recycles target arrays and bumps _version */
	Graphics_flush((Graphics *)source);
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, AS3_NN(Graphics *, source)->_paths))); i++) {
		p = ((As3List *)List_getObj(AS3_NN(Graphics *, source)->_paths, i));
		srcPts = ((As3List *)List_getObj(p, 2));
		pts = Graphics_takePoints((Graphics *)self);
		for (j = 0; (int64_t)j < (int64_t)(List_length(AS3_NN(As3List *, srcPts))); j++) {
			List_push(AS3_NN(As3List *, pts), List_get(srcPts, j));
		}
		entry = Graphics_takePath((Graphics *)self);
		List_set(entry, 0, List_get(p, 0));
		List_set(entry, 1, List_get(p, 1));
		List_set(entry, 2, any_obj(pts));
		List_push(AS3_NN(As3List *, self->_paths), any_obj(entry));
	}
}

As3List *Graphics_bounds(Graphics *self)
{
	As3List *b = NULL;
	AS3_SELF(self);
	b = Graphics_boundsShared((Graphics *)self);
	return ((b == NULL) ? NULL : List_slice(AS3_NN(As3List *, b), 0, 16777215));
	return NULL;
}

/* the kept bounds themselves: read them, never change them */
As3List *Graphics_boundsShared(Graphics *self)
{
	AS3_SELF(self);
	Graphics_flush((Graphics *)self);
	if (self->_boundsVersion != self->_version) {
		AS3_STORE_FIELD(As3List *, self, self->_boundsKept, Graphics_boundsNow((Graphics *)self));
		self->_boundsVersion = self->_version;
	}
	return self->_boundsKept;
	return NULL;
}

As3List *Graphics_boundsNow(Graphics *self)
{
	As3List *b = NULL;
	int32_t p = 0;
	As3List *pts = NULL;
	Number half = NAN;
	int32_t i = 0;
	As3List *_t1;
	Number _t2;
	As3List *_t3;
	Number _t4;
	As3List *_t5;
	Number _t6;
	As3List *_t7;
	Number _t8;
	AS3_SELF(self);
	b = NULL;
	for (p = 0; (int64_t)p < (int64_t)(List_length(AS3_NN(As3List *, self->_paths))); p++) {
		pts = ((As3List *)any_to_obj(dyn_index_in(&Graphics_class, List_get(self->_paths, p), any_num(2))));
		half = (!any_is_null(dyn_index_in(&Graphics_class, List_get(self->_paths, p), any_num(1))) ? ((Number)(any_to_num(dyn_index_in(&Graphics_class, dyn_index_in(&Graphics_class, List_get(self->_paths, p), any_num(1)), any_num(0)))) / 2) : 0);
		for (i = 0; (int64_t)((int64_t)i + 1) < (int64_t)(List_length(AS3_NN(As3List *, pts))); i += 2) {
			if (isnan((Number)(any_to_num(List_get(pts, i))))) {
				continue;
			}
			if (b == NULL) {
				b = ((self->_boundsKept != NULL) ? self->_boundsKept : LIST(any_num(0), any_num(0), any_num(0), any_num(0)));
				List_set(b, 0, any_num((any_to_num(List_get(pts, i)) - half)));
				List_set(b, 1, any_num((any_to_num(List_getN(pts, (Number)(((int64_t)i + 1)))) - half)));
				List_set(b, 2, any_add(List_get(pts, i), any_num(half)));
				List_set(b, 3, any_add(List_getN(pts, (Number)(((int64_t)i + 1))), any_num(half)));
			} else {
				_t1 = b, _t2 = Math_min(any_to_num(List_get(b, 0)), (any_to_num(List_get(pts, i)) - half)), List_set(_t1, 0, any_num(_t2));
				_t3 = b, _t4 = Math_min(any_to_num(List_get(b, 1)), (any_to_num(List_getN(pts, (Number)(((int64_t)i + 1)))) - half)), List_set(_t3, 1, any_num(_t4));
				_t5 = b, _t6 = Math_max(any_to_num(List_get(b, 2)), any_to_num(any_add(List_get(pts, i), any_num(half)))), List_set(_t5, 2, any_num(_t6));
				_t7 = b, _t8 = Math_max(any_to_num(List_get(b, 3)), any_to_num(any_add(List_getN(pts, (Number)(((int64_t)i + 1))), any_num(half)))), List_set(_t7, 3, any_num(_t8));
			}
		}
	}
	return b;
	return NULL;
}

/* Geometric hit test in this Graphics object's local coordinate space without allocating. */
bool Graphics_hitTestLocal(Graphics *self, Number lx, Number ly)
{
	As3List *b = NULL;
	int32_t p = 0;
	As3List *path = NULL;
	As3List *pts = NULL;
	bool inside = false;
	int32_t i = 0;
	int32_t start = 0;
	int32_t end = 0;
	int32_t j = 0;
	Number ax = NAN;
	Number ay = NAN;
	int32_t nj = 0;
	Number bx = NAN;
	Number by = NAN;
	Number half = NAN;
	Number r2 = NAN;
	int32_t k = 0;
	Number sx = NAN;
	Number sy = NAN;
	Number dx = NAN;
	Number dy = NAN;
	Number len2 = NAN;
	Number px = NAN;
	Number py = NAN;
	Number t = NAN;
	Number cx = NAN;
	Number cy = NAN;
	AS3_SELF(self);
	Graphics_flush((Graphics *)self);
	b = Graphics_boundsShared((Graphics *)self);
	if (((((b == NULL) || (lx < any_to_num(List_get(b, 0)))) || (lx >= any_to_num(List_get(b, 2)))) || (ly < any_to_num(List_get(b, 1)))) || (ly >= any_to_num(List_get(b, 3)))) {
		return false;
	}
	for (p = 0; (int64_t)p < (int64_t)(List_length(AS3_NN(As3List *, self->_paths))); p++) {
		path = ((As3List *)List_getObj(self->_paths, p));
		pts = ((As3List *)List_getObj(path, 2));
		if (!any_is_null(List_get(path, 0))) {
			inside = false;
			i = 0;
			while ((int64_t)((int64_t)i + 1) < (int64_t)(List_length(AS3_NN(As3List *, pts)))) {
				if (isnan((Number)(any_to_num(List_get(pts, i))))) {
					i += 2;
					continue;
				}
				start = i;
				while (((int64_t)((int64_t)i + 1) < (int64_t)(List_length(AS3_NN(As3List *, pts)))) && !(isnan((Number)(any_to_num(List_get(pts, i)))))) {
					i += 2;
				}
				end = i;
				if (((int64_t)end - start) >= 6) {
					for (j = start; j < end; j += 2) {
						ax = any_to_num(List_get(pts, j));
						ay = any_to_num(List_getN(pts, (Number)(((int64_t)j + 1))));
						nj = AS3_INT(((((int64_t)j + 2) < end) ? (Number)(((int64_t)j + 2)) : start));
						bx = any_to_num(List_get(pts, nj));
						by = any_to_num(List_getN(pts, (Number)(((int64_t)nj + 1))));
						if ((((ay > ly)) != ((by > ly))) && (lx < (ax + ((Number)(((ly - ay)) * ((bx - ax))) / ((by - ay)))))) {
							inside = !inside;
						}
					}
				}
			}
			if (inside) {
				return true;
			}
		}
		if (!any_is_null(List_get(path, 1))) {
			half = (any_to_num(dyn_index_in(&Graphics_class, List_get(path, 1), any_num(0))) * 0.5);
			r2 = (half * half);
			for (k = 0; (int64_t)((int64_t)k + 3) < (int64_t)(List_length(AS3_NN(As3List *, pts))); k += 2) {
				if (isnan((Number)(any_to_num(List_get(pts, k)))) || isnan((Number)(any_to_num(List_getN(pts, (Number)(((int64_t)k + 2))))))) {
					continue;
				}
				sx = any_to_num(List_get(pts, k));
				sy = any_to_num(List_getN(pts, (Number)(((int64_t)k + 1))));
				dx = (any_to_num(List_getN(pts, (Number)(((int64_t)k + 2)))) - sx);
				dy = (any_to_num(List_getN(pts, (Number)(((int64_t)k + 3)))) - sy);
				len2 = ((dx * dx) + (dy * dy));
				px = (lx - sx);
				py = (ly - sy);
				t = ((len2 > 0) ? ((Number)(((px * dx) + (py * dy))) / len2) : 0);
				if (t < 0) {
					t = 0;
				} else if (t > 1) {
					t = 1;
				}
				cx = (px - (t * dx));
				cy = (py - (t * dy));
				if (((cx * cx) + (cy * cy)) <= r2) {
					return true;
				}
			}
		}
	}
	return false;
	return false;
}

/* does the GPU draw every path by itself into target (flash/raster.c GraphicsRaster_recordable: target */
/* recorded, fills that are an opaque colour or a gradient along one axis over one rectangle, and opaque */
/* strokes, which are rectangles too: strokeRuns)? Then render() goes straight into target, with no layer */
/* of its own (DisplayObject.drawContent) */
bool Graphics_recordableOn(Graphics *self, BitmapData *target, As3List *m, As3List *ct)
{
	int32_t runs = 0;
	int32_t p = 0;
	As3List *path = NULL;
	As3List *s = NULL;
	int32_t k = 0;
	Number ex = NAN;
	Number ey = NAN;
	As3List *pts = NULL;
	int32_t i = 0;
	Number x = NAN;
	Number y = NAN;
	int32_t _t1;
	AS3_SELF(self);
	Graphics_flush((Graphics *)self);
	if ((int64_t)(List_length(AS3_NN(As3List *, self->_paths))) == (int64_t)0) {
		return false;
	}
	runs = 0;
	for (p = 0; (int64_t)p < (int64_t)(List_length(AS3_NN(As3List *, self->_paths))); p++) {
		path = ((As3List *)List_getObj(self->_paths, p));
		if (!any_is_null(List_get(path, 1))) {
			if (!(NativePicture_recorded((const BitmapData *)target)) || ((int64_t)(AS3_SHR((int32_t)(Graphics_argb(AS3_UINT(any_to_num(dyn_index_in(&Graphics_class, List_get(path, 1), any_num(1)))), any_to_num(dyn_index_in(&Graphics_class, List_get(path, 1), any_num(2))), ct)), 24)) != (int64_t)255)) {
				return false;
			}
			/* a translucent stroke: pixel by pixel on the CPU */
			s = ((As3List *)List_getObj(path, 2));
			for (k = 0; (int64_t)((int64_t)k + 3) < (int64_t)(List_length(AS3_NN(As3List *, s))); k += 2) {
				if (isnan((Number)(any_to_num(List_get(s, k)))) || isnan((Number)(any_to_num(List_getN(s, (Number)(((int64_t)k + 2))))))) {
					continue;
				}
				ex = (any_to_num(List_getN(s, (Number)(((int64_t)k + 2)))) - any_to_num(List_get(s, k)));
				ey = (any_to_num(List_getN(s, (Number)(((int64_t)k + 3)))) - any_to_num(List_getN(s, (Number)(((int64_t)k + 1)))));
				runs = AS3_INT((_t1 = runs, (_t1 + (Math_min(Math_abs(((any_to_num(List_get(m, 0)) * ex) + (any_to_num(List_get(m, 2)) * ey))), Math_abs(((any_to_num(List_get(m, 1)) * ex) + (any_to_num(List_get(m, 3)) * ey)))) + 1))));
			}
			if (runs > Graphics_STROKE_RUNS) {
				return false;
			}
		}
		if (any_is_null(List_get(path, 0))) {
			continue;
		}
		pts = Graphics__scratchPts;
		List_setLength(pts, 0, ANY_UNDEF);
		for (i = 0; ((int64_t)i + 1) < any_to_num(dyn_get_site(&_dx1, &Graphics_class, List_get(path, 2), "length")); i += 2) {
			x = any_to_num(dyn_index_in(&Graphics_class, List_get(path, 2), any_num(i)));
			y = any_to_num(dyn_index_in(&Graphics_class, List_get(path, 2), any_num(((int64_t)i + 1))));
			if (isnan((Number)x)) {
				List_pushAll(AS3_NN(As3List *, pts), 2, (Any[]){any_num(NAN), any_num(NAN)});
			} else {
				List_pushAll(AS3_NN(As3List *, pts), 2, (Any[]){any_add(any_num(((any_to_num(List_get(m, 0)) * x) + (any_to_num(List_get(m, 2)) * y))), List_get(m, 4)), any_add(any_num(((any_to_num(List_get(m, 1)) * x) + (any_to_num(List_get(m, 3)) * y))), List_get(m, 5))});
			}
		}
		if (!(GraphicsRaster_recordable(target, pts, ((As3List *)List_getObj(path, 0)), m, ct))) {
			return false;
		}
	}
	return true;
	return false;
}

void Graphics_render(Graphics *self, BitmapData *target, As3List *m, As3List *ct)
{
	As3List *pts = NULL;
	int32_t p = 0;
	As3List *path = NULL;
	int32_t i = 0;
	Number x = NAN;
	Number y = NAN;
	BitmapData *_t1;
	As3List *_t2;
	As3List *_t3;
	Number _t4;
	AS3_SELF(self);
	Graphics_flush((Graphics *)self);
	pts = Graphics__scratchPts;
	for (p = 0; (int64_t)p < (int64_t)(List_length(AS3_NN(As3List *, self->_paths))); p++) {
		path = ((As3List *)List_getObj(self->_paths, p));
		List_setLength(pts, 0, ANY_UNDEF);
		for (i = 0; ((int64_t)i + 1) < any_to_num(dyn_get_site(&_dx2, &Graphics_class, List_get(path, 2), "length")); i += 2) {
			x = any_to_num(dyn_index_in(&Graphics_class, List_get(path, 2), any_num(i)));
			y = any_to_num(dyn_index_in(&Graphics_class, List_get(path, 2), any_num(((int64_t)i + 1))));
			if (isnan((Number)x)) {
				List_pushAll(AS3_NN(As3List *, pts), 2, (Any[]){any_num(NAN), any_num(NAN)});
			} else {
				List_pushAll(AS3_NN(As3List *, pts), 2, (Any[]){any_add(any_num(((any_to_num(List_get(m, 0)) * x) + (any_to_num(List_get(m, 2)) * y))), List_get(m, 4)), any_add(any_num(((any_to_num(List_get(m, 1)) * x) + (any_to_num(List_get(m, 3)) * y))), List_get(m, 5))});
			}
		}
		if (!any_is_null(List_get(path, 0))) {
			Graphics_fillPolygon(target, pts, ((As3List *)List_getObj(path, 0)), m, ct);
		}
		if (!any_is_null(List_get(path, 1))) {
			_t1 = target, _t2 = pts, _t3 = ((As3List *)List_getObj(path, 1)), _t4 = Math_sqrt(Math_abs(((any_to_num(List_get(m, 0)) * any_to_num(List_get(m, 3))) - (any_to_num(List_get(m, 1)) * any_to_num(List_get(m, 2)))))), Graphics_strokePolygon(_t1, _t2, _t3, _t4, ct);
		}
	}
}

uint32_t Graphics_argb(uint32_t rgb, Number alpha, As3List *ct)
{
	int32_t r = 0;
	int32_t g = 0;
	int32_t b = 0;
	int32_t a = 0;
	r = AS3_INT(Math_max(0, Math_min(255, any_to_num(any_add(any_num(((((AS3_SAR((int32_t)(rgb), 16)) & 255)) * any_to_num(List_get(ct, 0)))), List_get(ct, 4))))));
	g = AS3_INT(Math_max(0, Math_min(255, any_to_num(any_add(any_num(((((AS3_SAR((int32_t)(rgb), 8)) & 255)) * any_to_num(List_get(ct, 1)))), List_get(ct, 5))))));
	b = AS3_INT(Math_max(0, Math_min(255, any_to_num(any_add(any_num(((((int32_t)(rgb) & 255)) * any_to_num(List_get(ct, 2)))), List_get(ct, 6))))));
	a = AS3_INT(Math_max(0, Math_min(255, any_to_num(any_add(any_num((Math_round((alpha * 255)) * any_to_num(List_get(ct, 3)))), List_get(ct, 7))))));
	return AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(a)) << (24 & 31)))) | (((int32_t)((uint32_t)r << (16 & 31))))) | (((int32_t)((uint32_t)g << (8 & 31))))) | b));
	return 0;
}

void Graphics_plot(BitmapData *target, int32_t x, int32_t y, uint32_t c)
{
	uint32_t a = 0;
	uint32_t d = 0;
	Number sa = NAN;
	Number da = NAN;
	Number oa = NAN;
	int32_t r = 0;
	int32_t g = 0;
	int32_t b = 0;
	int32_t _t1;
	int32_t _t2;
	if ((((x < 0) || (y < 0)) || (x >= target->width)) || (y >= target->height)) {
		return;
	}
	a = AS3_SHR((int32_t)(c), 24);
	if ((int64_t)a == (int64_t)0) {
		return;
	}
	if ((int64_t)a == (int64_t)255) {
		BitmapData_setPixel32((BitmapData *)target, x, y, c);
		return;
	}
	d = BitmapData_getPixel32((BitmapData *)target, x, y);
	sa = ((Number)a / 255);
	da = ((Number)(AS3_SHR((int32_t)(d), 24)) / 255);
	oa = (sa + (da * ((1 - sa))));
	r = AS3_INT(Math_round(((Number)((((((AS3_SAR((int32_t)(c), 16)) & 255)) * sa) + (((((AS3_SAR((int32_t)(d), 16)) & 255)) * da) * ((1 - sa))))) / oa)));
	g = AS3_INT(Math_round(((Number)((((((AS3_SAR((int32_t)(c), 8)) & 255)) * sa) + (((((AS3_SAR((int32_t)(d), 8)) & 255)) * da) * ((1 - sa))))) / oa)));
	b = AS3_INT(Math_round(((Number)((((((int32_t)(c) & 255)) * sa) + (((((int32_t)(d) & 255)) * da) * ((1 - sa))))) / oa)));
	_t1 = x, _t2 = y, BitmapData_setPixel32((BitmapData *)target, _t1, _t2, AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(Math_round((oa * 255)))) << (24 & 31)))) | (((int32_t)((uint32_t)r << (16 & 31))))) | (((int32_t)((uint32_t)g << (8 & 31))))) | b)));
}

/* the fill of one path: flash/raster.c (GraphicsRaster_fillPolygon), the scan-line fill with the same */
/* colours and blending as Graphics written in AS3 (solid, linear / radial gradient, bitmap fill) */
void Graphics_fillPolygon(BitmapData *target, As3List *pts, As3List *fill, As3List *m, As3List *ct)
{
	GraphicsRaster_fillPolygon(target, pts, fill, m, ct);
}

/* An opaque segment: the pixels of the loop in strokePolygon (a w x w square at every step of the */
/* Bresenham line), written as one rectangle for each run of steps along the longer axis. A fillRect is */
/* recorded by the GPU and a setPixel32 is not: a canvas with lines in it stayed on the CPU */
/* (T_StrokePixels). */
void Graphics_strokeRuns(BitmapData *target, int32_t x0, int32_t y0_, int32_t x1, int32_t y1_, int32_t w, uint32_t c)
{
	int32_t dx = 0;
	int32_t dy = 0;
	int32_t sx = 0;
	int32_t sy = 0;
	int32_t err = 0;
	bool flat = false;
	int32_t fromX = 0;
	int32_t fromY = 0;
	int32_t lastX = 0;
	int32_t lastY = 0;
	bool end = false;
	int32_t e2 = 0;
	Rectangle *_t1;
	Rectangle *_t2;
	Rectangle *_t3;
	Rectangle *_t4;
	Rectangle *_t5;
	Rectangle *_t6;
	Rectangle *_t7;
	Rectangle *_t8;
	if ((x0 == x1) || (y0_ == y1_)) {
		/* upright or level: one run. The loop below took a step a pixel (Naya's Quest's grid: 10 lines of 240 */
		/* pixels a frame, with the slanted ones a tenth of its frame in Azahar, 2026-12-17) */
		_t1 = Graphics__scratchRect, _t1->x = (Math_min(x0, x1) - (AS3_SAR(w, 1)));
		_t2 = Graphics__scratchRect, _t2->y = (Math_min(y0_, y1_) - (AS3_SAR(w, 1)));
		_t3 = Graphics__scratchRect, _t3->width = (Math_abs((Number)(((int64_t)x1 - x0))) + w);
		_t4 = Graphics__scratchRect, _t4->height = (Math_abs((Number)(((int64_t)y1_ - y0_))) + w);
		BitmapData_fillRect((BitmapData *)target, (*Graphics__scratchRect), c);
		return;
	}
	dx = AS3_INT(Math_abs((Number)(((int64_t)x1 - x0))));
	dy = AS3_INT((-(Math_abs((Number)(((int64_t)y1_ - y0_))))));
	sx = ((x0 < x1) ? 1 : (-1));
	sy = ((y0_ < y1_) ? 1 : (-1));
	err = (int32_t)(uint32_t)(((int64_t)dx + dy));
	flat = (dx >= (-(Number)dy));
	fromX = x0;
	fromY = y0_;
	while (true) {
		lastX = x0;
		lastY = y0_;
		end = ((x0 == x1) && (y0_ == y1_));
		if (!end) {
			e2 = AS3_INT(((Number)2 * err));
			if (e2 >= dy) {
				err += dy;
				x0 += sx;
			}
			if (e2 <= dx) {
				err += dx;
				y0_ += sy;
			}
		}
		if (end || ((flat ? (y0_ != lastY) : (x0 != lastX)))) {
			_t5 = Graphics__scratchRect, _t5->x = (Math_min(fromX, lastX) - (AS3_SAR(w, 1)));
			_t6 = Graphics__scratchRect, _t6->y = (Math_min(fromY, lastY) - (AS3_SAR(w, 1)));
			_t7 = Graphics__scratchRect, _t7->width = (Math_abs((Number)(((int64_t)lastX - fromX))) + w);
			_t8 = Graphics__scratchRect, _t8->height = (Math_abs((Number)(((int64_t)lastY - fromY))) + w);
			BitmapData_fillRect((BitmapData *)target, (*Graphics__scratchRect), c);
			if (end) {
				break;
			}
			fromX = x0;
			fromY = y0_;
		}
	}
}

void Graphics_strokePolygon(BitmapData *target, As3List *pts, As3List *line, Number scale, As3List *ct)
{
	uint32_t c = 0;
	int32_t w = 0;
	int32_t i = 0;
	int32_t x0 = 0;
	int32_t y0_ = 0;
	int32_t x1 = 0;
	int32_t y1_ = 0;
	int32_t dx = 0;
	int32_t dy = 0;
	int32_t sx = 0;
	int32_t sy = 0;
	int32_t err = 0;
	int32_t oy = 0;
	int32_t ox = 0;
	int32_t e2 = 0;
	c = Graphics_argb(AS3_UINT(any_to_num(List_get(line, 1))), any_to_num(List_get(line, 2)), ct);
	if ((int64_t)(AS3_SHR((int32_t)(c), 24)) == (int64_t)0) {
		return;
	}
	/* an invisible line (lineStyle(0, 0, 0) in Level Up!): plot draws nothing anyway */
	w = AS3_INT(Math_max(1, Math_round((any_to_num(List_get(line, 0)) * scale))));
	for (i = 0; (int64_t)((int64_t)i + 3) < (int64_t)(List_length(AS3_NN(As3List *, pts))); i += 2) {
		if (isnan((Number)(any_to_num(List_get(pts, i)))) || isnan((Number)(any_to_num(List_getN(pts, (Number)(((int64_t)i + 2))))))) {
			continue;
		}
		x0 = AS3_INT(as3_floor(any_to_num(List_get(pts, i))));
		y0_ = AS3_INT(as3_floor(any_to_num(List_getN(pts, (Number)(((int64_t)i + 1))))));
		x1 = AS3_INT(as3_floor(any_to_num(List_getN(pts, (Number)(((int64_t)i + 2))))));
		y1_ = AS3_INT(as3_floor(any_to_num(List_getN(pts, (Number)(((int64_t)i + 3))))));
		dx = AS3_INT(Math_abs((Number)(((int64_t)x1 - x0))));
		dy = AS3_INT((-(Math_abs((Number)(((int64_t)y1_ - y0_))))));
		sx = ((x0 < x1) ? 1 : (-1));
		sy = ((y0_ < y1_) ? 1 : (-1));
		err = (int32_t)(uint32_t)(((int64_t)dx + dy));
		if ((int64_t)(AS3_SHR((int32_t)(c), 24)) == (int64_t)255) {
			if ((w != 1) || !(GraphicsRaster_strokeLine(target, x0, y0_, x1, y1_, c))) {
				Graphics_strokeRuns(target, x0, y0_, x1, y1_, w, c);
			}
			continue;
		}
		while (true) {
			if (w == 1) {
				Graphics_plot(target, x0, y0_, c);
			} else {
				for (oy = 0; oy < w; oy++) {
					for (ox = 0; ox < w; ox++) {
						Graphics_plot(target, (int32_t)(uint32_t)(((int64_t)((int64_t)x0 - (AS3_SAR(w, 1))) + ox)), (int32_t)(uint32_t)(((int64_t)((int64_t)y0_ - (AS3_SAR(w, 1))) + oy)), c);
					}
				}
			}
			if ((x0 == x1) && (y0_ == y1_)) {
				break;
			}
			e2 = AS3_INT(((Number)2 * err));
			if (e2 >= dy) {
				err += dy;
				x0 += sx;
			}
			if (e2 <= dx) {
				err += dx;
				y0_ += sy;
			}
		}
	}
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Graphics_fields(Graphics *self)
{
	AS3_STORE_FIELD(As3List *, self, self->_paths, List_new());
	AS3_STORE_FIELD(As3List *, self, self->_points, List_new());
	self->_x = 0;
	self->_y = 0;
	self->_version = 0;
	self->_boundsVersion = (-1);
}

bool Graphics_inited;
void Graphics_static_init(void)
{
	if (Graphics_inited)
		return;
	Graphics_inited = true;
	Graphics__scratchPts = List_new();
	Graphics__scratchRect = Rectangle_alloc(0, 0, 0, 0);
}
