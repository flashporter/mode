/* org/flixel/FlxSprite.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */

const char FlxSprite_ImgDefault[] = "org/flixel/data/default.png";
static const GameVT FlxSprite_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxBasic_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxSprite_resetHelpers = (void *)FlxSprite_resetHelpers,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxObject_hurt = (void *)FlxObject_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef FlxSprite_gcRefs[] = {
	{(uint16_t)offsetof(FlxSprite, cameras), 0},
	{(uint16_t)offsetof(FlxSprite, velocity), 0},
	{(uint16_t)offsetof(FlxSprite, acceleration), 0},
	{(uint16_t)offsetof(FlxSprite, drag), 0},
	{(uint16_t)offsetof(FlxSprite, maxVelocity), 0},
	{(uint16_t)offsetof(FlxSprite, scrollFactor), 0},
	{(uint16_t)offsetof(FlxSprite, _point), 0},
	{(uint16_t)offsetof(FlxSprite, _rect), 0},
	{(uint16_t)offsetof(FlxSprite, last), 0},
	{(uint16_t)offsetof(FlxSprite, path), 0},
	{(uint16_t)offsetof(FlxSprite, origin), 0},
	{(uint16_t)offsetof(FlxSprite, offset), 0},
	{(uint16_t)offsetof(FlxSprite, scale), 0},
	{(uint16_t)offsetof(FlxSprite, blend), 0},
	{(uint16_t)offsetof(FlxSprite, framePixels), 0},
	{(uint16_t)offsetof(FlxSprite, _animations), 0},
	{(uint16_t)offsetof(FlxSprite, _curAnim), 0},
	{(uint16_t)offsetof(FlxSprite, _callback), 1},
	{(uint16_t)offsetof(FlxSprite, _pixels), 0},
	{(uint16_t)offsetof(FlxSprite, _flashPoint), 0},
	{(uint16_t)offsetof(FlxSprite, _flashRect), 0},
	{(uint16_t)offsetof(FlxSprite, _flashRect2), 0},
	{(uint16_t)offsetof(FlxSprite, _flashPointZero), 0},
	{(uint16_t)offsetof(FlxSprite, _colorTransform), 0},
	{(uint16_t)offsetof(FlxSprite, _matrix), 0},
};
const As3Class FlxSprite_class = {
	"FlxSprite", &FlxObject_class, NULL,
	.gvt = &FlxSprite_gvt,
	.gcRefs = FlxSprite_gcRefs,
	.gcRefCount = 25,
};

FlxSprite *FlxSprite_new(Number X, Number Y, const void *SimpleGraphic)
{
	if (!FlxSprite_inited)
		FlxSprite_static_init();
	FlxSprite *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxSprite_class;
	self->x = NAN;
	self->y = NAN;
	self->width = NAN;
	self->height = NAN;
	self->mass = NAN;
	self->elasticity = NAN;
	self->angle = NAN;
	self->angularVelocity = NAN;
	self->angularAcceleration = NAN;
	self->angularDrag = NAN;
	self->maxAngular = NAN;
	self->_flickerTimer = NAN;
	self->health = NAN;
	self->pathSpeed = NAN;
	self->pathAngle = NAN;
	self->_frameTimer = NAN;
	AS3_STORE_WB_ANY(self->_callback, ANY_NULL);
	self->_alpha = NAN;
	self->_bakedRotation = NAN;
	FlxSprite_ctor(self, X, Y, SimpleGraphic);
	return self;
}

/**
 * Creates a white 8x8 square <code>FlxSprite</code> at the specified position.
 * Optionally can load a simple, one-frame graphic instead.
 *
 * @param	X				The initial X position of the sprite.
 * @param	Y				The initial Y position of the sprite.
 * @param	SimpleGraphic	The graphic you want to display (OPTIONAL - for simple stuff only, do NOT use for animated images!).
 */
void FlxSprite_ctor(FlxSprite *self, Number X, Number Y, const void *SimpleGraphic)
{
	SUPER(FlxObject_ctor((FlxObject *)self, X, Y, 0, 0));
	self->health = 1;
	AS3_STORE_FIELD(Point *, self, self->_flashPoint, Point_alloc(0, 0));
	AS3_STORE_FIELD(Rectangle *, self, self->_flashRect, Rectangle_alloc(0, 0, 0, 0));
	AS3_STORE_FIELD(Rectangle *, self, self->_flashRect2, Rectangle_alloc(0, 0, 0, 0));
	AS3_STORE_FIELD(Point *, self, self->_flashPointZero, Point_alloc(0, 0));
	AS3_STORE_FIELD(FlxPoint *, self, self->offset, FlxPoint_new(0, 0));
	AS3_STORE_FIELD(FlxPoint *, self, self->origin, FlxPoint_new(0, 0));
	AS3_STORE_FIELD(FlxPoint *, self, self->scale, FlxPoint_new(1.0, 1.0));
	self->_alpha = 1;
	self->_color = AS3_UINT(0x00ffffff);
	AS3_STORE_FIELD(const char *, self, self->blend, NULL);
	self->antialiasing = false;
	AS3_STORE_FIELD(As3List *, self, self->cameras, NULL);
	self->finished = false;
	self->_facing = (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT));
	AS3_STORE_FIELD(As3List *, self, self->_animations, List_new());
	self->_flipped = 0;
	AS3_STORE_FIELD(FlxAnim *, self, self->_curAnim, NULL);
	self->_curFrame = 0;
	self->_curIndex = 0;
	self->_frameTimer = 0;
	AS3_STORE_FIELD(Matrix *, self, self->_matrix, as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix)));
	AS3_STORE_WB_ANY(self->_callback, any_obj(NULL));
	if (SimpleGraphic == NULL) {
		SimpleGraphic = FlxSprite_ImgDefault;
	}
	FlxSprite_loadGraphic((FlxSprite *)self, SimpleGraphic, false, false, 0, 0, false);
}

/**
 * Clean up memory.
 */
void FlxSprite_destroy(FlxSprite *self)
{
	FlxAnim *a = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if (self->_animations != NULL) {
		i = 0;
		l = AS3_NN(As3List *, self->_animations)->length;
		while (i < l) {
			a = AS3_ITEM_TO(FlxAnim *, (_t1 = self->_animations, _t2 = i++, List_get(_t1, (int32_t)(_t2))), (_t1 = self->_animations, _t2 = i++, List_getObj(_t1, (int32_t)(_t2))), &FlxAnim_class);
			if (a != NULL) {
				FlxAnim_destroy((FlxAnim *)a);
			}
		}
		AS3_STORE_FIELD(As3List *, self, self->_animations, NULL);
	}
	AS3_STORE_FIELD(Point *, self, self->_flashPoint, NULL);
	AS3_STORE_FIELD(Rectangle *, self, self->_flashRect, NULL);
	AS3_STORE_FIELD(Rectangle *, self, self->_flashRect2, NULL);
	AS3_STORE_FIELD(Point *, self, self->_flashPointZero, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->offset, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->origin, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->scale, NULL);
	AS3_STORE_FIELD(FlxAnim *, self, self->_curAnim, NULL);
	AS3_STORE_FIELD(Matrix *, self, self->_matrix, NULL);
	AS3_STORE_WB_ANY(self->_callback, any_obj(NULL));
	AS3_STORE_FIELD(BitmapData *, self, self->framePixels, NULL);
}

/**
 * Load an image from an embedded graphic file.
 *
 * @param	Graphic		The image you want to use.
 * @param	Animated	Whether the Graphic parameter is a single sprite or a row of sprites.
 * @param	Reverse		Whether you need this class to generate horizontally flipped versions of the animation frames.
 * @param	Width		Optional, specify the width of your sprite (helps FlxSprite figure out what to do with non-square sprites or sprite sheets).
 * @param	Height		Optional, specify the height of your sprite (helps FlxSprite figure out what to do with non-square sprites or sprite sheets).
 * @param	Unique		Optional, whether the graphic should be a unique instance in the graphics cache.  Default is false.
 *
 * @return	This FlxSprite instance (nice for chaining stuff together, if you're into that).
 */
FlxSprite *FlxSprite_loadGraphic(FlxSprite *self, const void *Graphic, bool Animated, bool Reverse, uint32_t Width, uint32_t Height, bool Unique)
{
	AS3_SELF(self);
	self->_bakedRotation = 0;
	AS3_STORE_FIELD(BitmapData *, self, self->_pixels, FlxG_addBitmap(Graphic, Reverse, Unique, NULL));
	if (Reverse) {
		self->_flipped = AS3_UINT(AS3_SAR(self->_pixels->width, 1));
	} else {
		self->_flipped = 0;
	}
	if ((int64_t)Width == (int64_t)0) {
		if (Animated) {
			Width = AS3_UINT(self->_pixels->height);
		} else if ((int64_t)self->_flipped > (int64_t)0) {
			Width = AS3_UINT((self->_pixels->width * 0.5));
		} else {
			Width = AS3_UINT(self->_pixels->width);
		}
	}
	self->width = (Number)((self->frameWidth = Width));
	if ((int64_t)Height == (int64_t)0) {
		if (Animated) {
			Height = AS3_UINT(self->width);
		} else {
			Height = AS3_UINT(self->_pixels->height);
		}
	}
	self->height = (Number)((self->frameHeight = Height));
	V_FlxSprite_resetHelpers(self);
	return self;
	return NULL;
}

/**
 * Create a pre-rotated sprite sheet from a simple sprite.
 * This can make a huge difference in graphical performance!
 *
 * @param	Graphic			The image you want to rotate and stamp.
 * @param	Rotations		The number of rotation frames the final sprite should have.  For small sprites this can be quite a large number (360 even) without any problems.
 * @param	Frame			If the Graphic has a single row of square animation frames on it, you can specify which of the frames you want to use here.  Default is -1, or "use whole graphic."
 * @param	AntiAliasing	Whether to use high quality rotations when creating the graphic.  Default is false.
 * @param	AutoBuffer		Whether to automatically increase the image size to accomodate rotated corners.  Default is false.  Will create frames that are 150% larger on each axis than the original frame or graphic.
 *
 * @return	This FlxSprite instance (nice for chaining stuff together, if you're into that).
 */
FlxSprite *FlxSprite_loadRotatedGraphic(FlxSprite *self, const void *Graphic, uint32_t Rotations, int32_t Frame, bool AntiAliasing, bool AutoBuffer)
{
	uint32_t rows = 0;
	BitmapData *brush = NULL;
	BitmapData *full = NULL;
	uint32_t rx = 0;
	uint32_t ry = 0;
	uint32_t fw = 0;
	uint32_t max = 0;
	uint32_t columns = 0;
	const char *key = NULL;
	bool skipGen = false;
	uint32_t row = 0;
	uint32_t column = 0;
	Number bakedAngle = NAN;
	uint32_t halfBrushWidth = 0;
	uint32_t halfBrushHeight = 0;
	uint32_t midpointX = 0;
	uint32_t midpointY = 0;
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	Number _t5;
	Number _t6;
	AS3_SELF(self);
	/* Create the brush and canvas */
	rows = AS3_UINT(Math_sqrt((Number)(Rotations)));
	brush = FlxG_addBitmap(Graphic, false, false, NULL);
	if (Frame >= 0) {
		/* Using just a segment of the graphic - find the right bit here */
		full = brush;
		brush = BitmapData_new(full->height, full->height, true, 4294967295);
		rx = AS3_UINT(((Number)Frame * brush->width));
		ry = 0;
		fw = AS3_UINT(full->width);
		if (rx >= fw) {
			ry = AS3_UINT(((Number)(AS3_UINT(((Number)rx / fw))) * brush->height));
			_t1 = as3_mod(rx, fw), rx = AS3_UINT(_t1), _t1;
		}
		self->_flashRect->x = (Number)(rx);
		self->_flashRect->y = (Number)(ry);
		self->_flashRect->width = brush->width;
		self->_flashRect->height = brush->height;
		BitmapData_copyPixels((BitmapData *)brush, (const BitmapData *)full, (*self->_flashRect), (*self->_flashPointZero), false);
	}
	max = AS3_UINT(brush->width);
	if ((int64_t)brush->height > (int64_t)max) {
		max = AS3_UINT(brush->height);
	}
	if (AutoBuffer) {
		_t2 = (max * 1.5), max = AS3_UINT(_t2), _t2;
	}
	columns = AS3_UINT(FlxU_ceil(((Number)Rotations / rows)));
	self->width = ((Number)max * columns);
	self->height = ((Number)max * rows);
	key = AS3_CAT(any_String(any_classref(Graphic)), ":", as3_num_str(Frame), ":", as3_num_str(self->width), "x", as3_num_str(self->height));
	skipGen = FlxG_checkBitmapCache(key);
	AS3_STORE_FIELD(BitmapData *, self, self->_pixels, FlxG_createBitmap(AS3_UINT(self->width), AS3_UINT(self->height), 0, true, key));
	self->width = (_t3 = self->_pixels->width, self->frameWidth = AS3_UINT(_t3), _t3);
	self->height = (_t4 = self->_pixels->height, self->frameHeight = AS3_UINT(_t4), _t4);
	self->_bakedRotation = ((Number)360 / Rotations);
	/* Generate a new sheet if necessary, then fix up the width and height */
	if (!skipGen) {
		row = 0;
		bakedAngle = 0;
		halfBrushWidth = AS3_UINT((brush->width * 0.5));
		halfBrushHeight = AS3_UINT((brush->height * 0.5));
		midpointX = AS3_UINT((max * 0.5));
		midpointY = AS3_UINT((max * 0.5));
		while (row < rows) {
			column = 0;
			while (column < columns) {
				Matrix_identity((Matrix *)self->_matrix);
				Matrix_translate((Matrix *)self->_matrix, (-(Number)halfBrushWidth), (-(Number)halfBrushHeight));
				Matrix_rotate((Matrix *)self->_matrix, (bakedAngle * 0.017453293));
				Matrix_translate((Matrix *)self->_matrix, (((Number)max * column) + midpointX), (Number)(midpointY));
				bakedAngle += self->_bakedRotation;
				BitmapData_draw((BitmapData *)self->_pixels, (const BitmapData *)brush, (const Matrix *)self->_matrix, NULL, NULL, NULL, AntiAliasing);
				column++;
			}
			_t5 = ((int64_t)midpointY + max), midpointY = AS3_UINT(_t5), _t5;
			row++;
		}
	}
	self->frameWidth = AS3_UINT((_t6 = self->width = (self->height = (Number)(max)), self->frameHeight = AS3_UINT(_t6), _t6));
	V_FlxSprite_resetHelpers(self);
	if (AutoBuffer) {
		self->width = brush->width;
		self->height = brush->height;
		FlxSprite_centerOffsets((FlxSprite *)self, false);
	}
	return self;
	return NULL;
}

/**
 * This function creates a flat colored square image dynamically.
 *
 * @param	Width		The width of the sprite you want to generate.
 * @param	Height		The height of the sprite you want to generate.
 * @param	Color		Specifies the color of the generated block.
 * @param	Unique		Whether the graphic should be a unique instance in the graphics cache.  Default is false.
 * @param	Key			Optional parameter - specify a string key to identify this graphic in the cache.  Trumps Unique flag.
 *
 * @return	This FlxSprite instance (nice for chaining stuff together, if you're into that).
 */
FlxSprite *FlxSprite_makeGraphic(FlxSprite *self, uint32_t Width, uint32_t Height, uint32_t Color, bool Unique, const char *Key)
{
	Number _t1;
	Number _t2;
	AS3_SELF(self);
	self->_bakedRotation = 0;
	AS3_STORE_FIELD(BitmapData *, self, self->_pixels, FlxG_createBitmap(Width, Height, Color, Unique, Key));
	self->width = (_t1 = self->_pixels->width, self->frameWidth = AS3_UINT(_t1), _t1);
	self->height = (_t2 = self->_pixels->height, self->frameHeight = AS3_UINT(_t2), _t2);
	V_FlxSprite_resetHelpers(self);
	return self;
	return NULL;
}

/**
 * Resets some important variables for sprite optimization and rendering.
 */
void FlxSprite_resetHelpers(FlxSprite *self)
{
	AS3_SELF(self);
	self->_flashRect->x = 0;
	self->_flashRect->y = 0;
	self->_flashRect->width = (Number)(self->frameWidth);
	self->_flashRect->height = (Number)(self->frameHeight);
	self->_flashRect2->x = 0;
	self->_flashRect2->y = 0;
	self->_flashRect2->width = self->_pixels->width;
	self->_flashRect2->height = self->_pixels->height;
	if ((((self->framePixels == NULL)) || ((self->framePixels->width != self->width))) || ((self->framePixels->height != self->height))) {
		AS3_STORE_FIELD(BitmapData *, self, self->framePixels, BitmapData_new(AS3_INT(self->width), AS3_INT(self->height), true, 4294967295));
	}
	FlxPoint_make((FlxPoint *)self->origin, (self->frameWidth * 0.5), (self->frameHeight * 0.5));
	BitmapData_copyPixels((BitmapData *)self->framePixels, (const BitmapData *)self->_pixels, (*self->_flashRect), (*self->_flashPointZero), false);
	self->frames = AS3_UINT(((((Number)self->_flashRect2->width / self->_flashRect->width)) * (((Number)self->_flashRect2->height / self->_flashRect->height))));
	if (self->_colorTransform != NULL) {
		BitmapData_colorTransform((BitmapData *)self->framePixels, (*self->_flashRect), (const ColorTransform *)self->_colorTransform);
	}
	self->_curIndex = 0;
}

/**
 * Automatically called after update() by the game loop,
 * this function just calls updateAnimation().
 */
void FlxSprite_postUpdate(FlxSprite *self)
{
	AS3_SELF(self);
	SUPER(FlxObject_postUpdate((FlxObject *)self));
	FlxSprite_updateAnimation((FlxSprite *)self);
}

/**
 * Called by game loop, updates then blits or renders current frame of animation to the screen
 */
void FlxSprite_draw(FlxSprite *self)
{
	FlxCamera *camera = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	Number _t3;
	Number _t4;
	AS3_SELF(self);
	if (self->_flickerTimer != 0) {
		self->_flicker = !self->_flicker;
		if (self->_flicker) {
			return;
		}
	}
	if (self->dirty) {
		/* rarely */
		V_FlxSprite_calcFrame(self);
	}
	if (self->cameras == NULL) {
		AS3_STORE_FIELD(As3List *, self, self->cameras, FlxG_cameras);
	}
	i = 0;
	l = AS3_NN(As3List *, self->cameras)->length;
	while (i < l) {
		camera = AS3_ITEM_TO(FlxCamera *, (_t1 = self->cameras, _t2 = i++, List_get(_t1, (int32_t)(_t2))), (_t1 = self->cameras, _t2 = i++, List_getObj(_t1, (int32_t)(_t2))), &FlxCamera_class);
		if (!(V_FlxObject_onScreen(self, camera))) {
			continue;
		}
		AS3_NN(FlxPoint *, self->_point)->x = ((_t3 = self->x, (_t3 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, camera)->scroll)->x * AS3_NN(FlxPoint *, self->scrollFactor)->x)))) - AS3_NN(FlxPoint *, self->offset)->x);
		AS3_NN(FlxPoint *, self->_point)->y = ((_t4 = self->y, (_t4 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, camera)->scroll)->y * AS3_NN(FlxPoint *, self->scrollFactor)->y)))) - AS3_NN(FlxPoint *, self->offset)->y);
		AS3_NN(FlxPoint *, self->_point)->x += (((AS3_NN(FlxPoint *, self->_point)->x > 0)) ? 0.0000001 : (-0.0000001));
		AS3_NN(FlxPoint *, self->_point)->y += (((AS3_NN(FlxPoint *, self->_point)->y > 0)) ? 0.0000001 : (-0.0000001));
		if (((((((self->angle == 0)) || ((self->_bakedRotation > 0)))) && ((AS3_NN(FlxPoint *, self->scale)->x == 1))) && ((AS3_NN(FlxPoint *, self->scale)->y == 1))) && ((self->blend == NULL))) {
			/* Simple render */
			self->_flashPoint->x = AS3_NN(FlxPoint *, self->_point)->x;
			self->_flashPoint->y = AS3_NN(FlxPoint *, self->_point)->y;
			BitmapData_copyPixels((BitmapData *)(AS3_NN(FlxCamera *, camera)->buffer), (const BitmapData *)self->framePixels, (*self->_flashRect), (*self->_flashPoint), true);
		} else {
			/* Advanced render */
			Matrix_identity((Matrix *)self->_matrix);
			Matrix_translate((Matrix *)self->_matrix, (-(AS3_NN(FlxPoint *, self->origin)->x)), (-(AS3_NN(FlxPoint *, self->origin)->y)));
			Matrix_scale((Matrix *)self->_matrix, AS3_NN(FlxPoint *, self->scale)->x, AS3_NN(FlxPoint *, self->scale)->y);
			if (((self->angle != 0)) && ((self->_bakedRotation <= 0))) {
				Matrix_rotate((Matrix *)self->_matrix, (self->angle * 0.017453293));
			}
			Matrix_translate((Matrix *)self->_matrix, (AS3_NN(FlxPoint *, self->_point)->x + AS3_NN(FlxPoint *, self->origin)->x), (AS3_NN(FlxPoint *, self->_point)->y + AS3_NN(FlxPoint *, self->origin)->y));
			BitmapData_draw((BitmapData *)(AS3_NN(FlxCamera *, camera)->buffer), (const BitmapData *)self->framePixels, (const Matrix *)self->_matrix, NULL, self->blend, NULL, self->antialiasing);
		}
		FlxBasic__VISIBLECOUNT++;
		if (FlxG_visualDebug && !self->ignoreDrawDebug) {
			V_FlxBasic_drawDebug(self, camera);
		}
	}
}

/**
 * This function draws or stamps one <code>FlxSprite</code> onto another.
 * This function is NOT intended to replace <code>draw()</code>!
 *
 * @param	Brush		The image you want to use as a brush or stamp or pen or whatever.
 * @param	X			The X coordinate of the brush's top left corner on this sprite.
 * @param	Y			They Y coordinate of the brush's top left corner on this sprite.
 */
void FlxSprite_stamp(FlxSprite *self, FlxSprite *Brush, int32_t X, int32_t Y)
{
	BitmapData *bitmapData = NULL;
	AS3_SELF(self);
	FlxSprite_drawFrame((FlxSprite *)Brush, false);
	bitmapData = AS3_NN(FlxSprite *, Brush)->framePixels;
	/* Simple draw */
	if (((((((AS3_NN(FlxSprite *, Brush)->angle == 0)) || ((AS3_NN(FlxSprite *, Brush)->_bakedRotation > 0)))) && ((AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, Brush)->scale)->x == 1))) && ((AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, Brush)->scale)->y == 1))) && ((AS3_NN(FlxSprite *, Brush)->blend == NULL))) {
		self->_flashPoint->x = X;
		self->_flashPoint->y = Y;
		self->_flashRect2->width = bitmapData->width;
		self->_flashRect2->height = bitmapData->height;
		BitmapData_copyPixels((BitmapData *)self->_pixels, (const BitmapData *)bitmapData, (*self->_flashRect2), (*self->_flashPoint), true);
		self->_flashRect2->width = self->_pixels->width;
		self->_flashRect2->height = self->_pixels->height;
		V_FlxSprite_calcFrame(self);
		return;
	}
	/* Advanced draw */
	Matrix_identity((Matrix *)self->_matrix);
	Matrix_translate((Matrix *)self->_matrix, (-(AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, Brush)->origin)->x)), (-(AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, Brush)->origin)->y)));
	Matrix_scale((Matrix *)self->_matrix, AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, Brush)->scale)->x, AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, Brush)->scale)->y);
	if (AS3_NN(FlxSprite *, Brush)->angle != 0) {
		Matrix_rotate((Matrix *)self->_matrix, (AS3_NN(FlxSprite *, Brush)->angle * 0.017453293));
	}
	Matrix_translate((Matrix *)self->_matrix, (X + AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, Brush)->origin)->x), (Y + AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, Brush)->origin)->y));
	BitmapData_draw((BitmapData *)self->_pixels, (const BitmapData *)bitmapData, (const Matrix *)self->_matrix, NULL, AS3_NN(FlxSprite *, Brush)->blend, NULL, AS3_NN(FlxSprite *, Brush)->antialiasing);
	V_FlxSprite_calcFrame(self);
}

/**
 * This function draws a line on this sprite from position X1,Y1
 * to position X2,Y2 with the specified color.
 *
 * @param	StartX		X coordinate of the line's start point.
 * @param	StartY		Y coordinate of the line's start point.
 * @param	EndX		X coordinate of the line's end point.
 * @param	EndY		Y coordinate of the line's end point.
 * @param	Color		The line's color.
 * @param	Thickness	How thick the line is in pixels (default value is 1).
 */
void FlxSprite_drawLine(FlxSprite *self, Number StartX, Number StartY, Number EndX, Number EndY, uint32_t Color, uint32_t Thickness)
{
	Graphics *gfx = NULL;
	Number alphaComponent = NAN;
	BitmapData *_t1;
	Matrix *_t2;
	AS3_SELF(self);
	/* Draw line */
	gfx = FlxG_flashGfx;
	Graphics_clear((Graphics *)gfx);
	Graphics_moveTo((Graphics *)gfx, StartX, StartY);
	alphaComponent = ((Number)((AS3_SAR((int32_t)(Color), 24)) & 0xFF) / 255);
	if (alphaComponent <= 0) {
		alphaComponent = 1;
	}
	Graphics_lineStyle((Graphics *)gfx, (Number)(Thickness), Color, alphaComponent, false, "normal", NULL, NULL, 3);
	Graphics_lineTo((Graphics *)gfx, EndX, EndY);
	/* Cache line to bitmap */
	_t1 = self->_pixels, _t2 = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix)), DisplayObject_drawOnto((DisplayObject *)FlxG_flashGfxSprite, _t1, false, _t2, false, as3_copy((ColorTransform[]){{1, 1, 1, 1, 0, 0, 0, 0}}, sizeof(ColorTransform)), NULL, NULL, false);
	self->dirty = true;
}

/**
 * Fills this sprite's graphic with a specific color.
 *
 * @param	Color		The color with which to fill the graphic, format 0xAARRGGBB.
 */
void FlxSprite_fill(FlxSprite *self, uint32_t Color)
{
	AS3_SELF(self);
	BitmapData_fillRect((BitmapData *)self->_pixels, (*self->_flashRect2), Color);
	if (self->_pixels != self->framePixels) {
		self->dirty = true;
	}
}

/**
 * Internal function for updating the sprite's animation.
 * Useful for cases when you need to update this but are buried down in too many supers.
 * This function is called automatically by <code>FlxSprite.postUpdate()</code>.
 */
void FlxSprite_updateAnimation(FlxSprite *self)
{
	uint32_t oldIndex = 0;
	int32_t angleHelper = 0;
	AS3_SELF(self);
	if (self->_bakedRotation > 0) {
		oldIndex = self->_curIndex;
		angleHelper = AS3_INT(as3_mod(self->angle, 360));
		if (angleHelper < 0) {
			angleHelper += 360;
		}
		self->_curIndex = AS3_UINT((((Number)angleHelper / self->_bakedRotation) + 0.5));
		if (oldIndex != self->_curIndex) {
			self->dirty = true;
		}
	} else if ((((self->_curAnim != NULL)) && ((AS3_NN(FlxAnim *, self->_curAnim)->delay > 0))) && ((AS3_NN(FlxAnim *, self->_curAnim)->looped || !self->finished))) {
		self->_frameTimer += FlxG_elapsed;
		while (self->_frameTimer > AS3_NN(FlxAnim *, self->_curAnim)->delay) {
			self->_frameTimer = (self->_frameTimer - AS3_NN(FlxAnim *, self->_curAnim)->delay);
			if ((int64_t)self->_curFrame == (int64_t)((int64_t)(AS3_NN(As3List *, AS3_NN(FlxAnim *, self->_curAnim)->frames)->length) - 1)) {
				if (AS3_NN(FlxAnim *, self->_curAnim)->looped) {
					self->_curFrame = 0;
				}
				self->finished = true;
			} else {
				self->_curFrame++;
			}
			self->_curIndex = AS3_UINT(any_to_num(List_get(AS3_NN(FlxAnim *, self->_curAnim)->frames, (int32_t)(self->_curFrame))));
			self->dirty = true;
		}
	}
	if (self->dirty) {
		V_FlxSprite_calcFrame(self);
	}
}

/**
 * Request (or force) that the sprite update the frame before rendering.
 * Useful if you are doing procedural generation or other weirdness!
 *
 * @param	Force	Force the frame to redraw, even if its not flagged as necessary.
 */
void FlxSprite_drawFrame(FlxSprite *self, bool Force)
{
	AS3_SELF(self);
	if (Force || self->dirty) {
		V_FlxSprite_calcFrame(self);
	}
}

/**
 * Adds a new animation to the sprite.
 *
 * @param	Name		What this animation should be called (e.g. "run").
 * @param	Frames		An array of numbers indicating what frames to play in what order (e.g. 1, 2, 3).
 * @param	FrameRate	The speed in frames per second that the animation should play at (e.g. 40 fps).
 * @param	Looped		Whether or not the animation is looped or just plays once.
 */
void FlxSprite_addAnimation(FlxSprite *self, const char *Name, As3List *Frames, Number FrameRate, bool Looped)
{
	AS3_SELF(self);
	List_push(AS3_NN(As3List *, self->_animations), any_obj(FlxAnim_new(Name, Frames, FrameRate, Looped)));
}

/**
 * Pass in a function to be called whenever this sprite's animation changes.
 *
 * @param	AnimationCallback		A function that has 3 parameters: a string name, a uint frame number, and a uint frame index.
 */
void FlxSprite_addAnimationCallback(FlxSprite *self, Any AnimationCallback)
{
	AS3_SELF(self);
	AS3_STORE_WB_ANY(self->_callback, AnimationCallback);
}

/**
 * Plays an existing animation (e.g. "run").
 * If you call an animation that is already playing it will be ignored.
 *
 * @param	AnimName	The string name of the animation you want to play.
 * @param	Force		Whether to force the animation to restart.
 */
void FlxSprite_play(FlxSprite *self, const char *AnimName, bool Force)
{
	uint32_t i = 0;
	uint32_t l = 0;
	AS3_SELF(self);
	if (((!Force && ((self->_curAnim != NULL))) && (as3_streq(AnimName, AS3_NN(FlxAnim *, self->_curAnim)->name))) && ((AS3_NN(FlxAnim *, self->_curAnim)->looped || !self->finished))) {
		return;
	}
	self->_curFrame = 0;
	self->_curIndex = 0;
	self->_frameTimer = 0;
	i = 0;
	l = AS3_NN(As3List *, self->_animations)->length;
	while (i < l) {
		if (as3_streq(any_to_str(dyn_get_site(&_dx1, NULL, List_get(self->_animations, (int32_t)(i)), "name")), AnimName)) {
			AS3_STORE_FIELD(FlxAnim *, self, self->_curAnim, AS3_ITEM_TO(FlxAnim *, List_get(self->_animations, (int32_t)(i)), List_getObj(self->_animations, (int32_t)(i)), &FlxAnim_class));
			if (AS3_NN(FlxAnim *, self->_curAnim)->delay <= 0) {
				self->finished = true;
			} else {
				self->finished = false;
			}
			self->_curIndex = AS3_UINT(any_to_num(List_get(AS3_NN(FlxAnim *, self->_curAnim)->frames, (int32_t)(self->_curFrame))));
			self->dirty = true;
			return;
		}
		i++;
	}
	FlxG_log(any_str(AS3_CAT("WARNING: No animation called \"", AnimName, "\"")));
}

/**
 * Tell the sprite to change to a random frame of animation
 * Useful for instantiating particles or other weird things.
 */
void FlxSprite_randomFrame(FlxSprite *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(FlxAnim *, self, self->_curAnim, NULL);
	self->_curIndex = AS3_UINT(AS3_INT((FlxG_random() * (((Number)self->_pixels->width / self->frameWidth)))));
	self->dirty = true;
}

/**
 * Helper function that just sets origin to (0,0)
 */
void FlxSprite_setOriginToCorner(FlxSprite *self)
{
	AS3_SELF(self);
	AS3_NN(FlxPoint *, self->origin)->x = (AS3_NN(FlxPoint *, self->origin)->y = 0);
}

/**
 * Helper function that adjusts the offset automatically to center the bounding box within the graphic.
 *
 * @param	AdjustPosition		Adjusts the actual X and Y position just once to match the offset change. Default is false.
 */
void FlxSprite_centerOffsets(FlxSprite *self, bool AdjustPosition)
{
	AS3_SELF(self);
	AS3_NN(FlxPoint *, self->offset)->x = (((self->frameWidth - self->width)) * 0.5);
	AS3_NN(FlxPoint *, self->offset)->y = (((self->frameHeight - self->height)) * 0.5);
	if (AdjustPosition) {
		self->x += AS3_NN(FlxPoint *, self->offset)->x;
		self->y += AS3_NN(FlxPoint *, self->offset)->y;
	}
}

As3List *FlxSprite_replaceColor(FlxSprite *self, uint32_t Color, uint32_t NewColor, bool FetchPositions)
{
	As3List *positions = NULL;
	uint32_t row = 0;
	uint32_t column = 0;
	uint32_t rows = 0;
	uint32_t columns = 0;
	AS3_SELF(self);
	positions = NULL;
	if (FetchPositions) {
		positions = List_new();
	}
	row = 0;
	rows = AS3_UINT(self->_pixels->height);
	columns = AS3_UINT(self->_pixels->width);
	while (row < rows) {
		column = 0;
		while (column < columns) {
			if (BitmapData_getPixel32((BitmapData *)self->_pixels, (int32_t)(column), (int32_t)(row)) == Color) {
				BitmapData_setPixel32((BitmapData *)self->_pixels, (int32_t)(column), (int32_t)(row), NewColor);
				if (FetchPositions) {
					List_push(AS3_NN(As3List *, positions), any_obj(FlxPoint_new((Number)(column), (Number)(row))));
				}
				self->dirty = true;
			}
			column++;
		}
		row++;
	}
	return positions;
	return NULL;
}

/**
 * Set <code>pixels</code> to any <code>BitmapData</code> object.
 * Automatically adjust graphic size and render helpers.
 */
BitmapData *FlxSprite_get_pixels(FlxSprite *self)
{
	AS3_SELF(self);
	return self->_pixels;
	return NULL;
}

/**
 * @private
 */
void FlxSprite_set_pixels(FlxSprite *self, BitmapData *Pixels)
{
	Number _t1;
	Number _t2;
	AS3_SELF(self);
	AS3_STORE_FIELD(BitmapData *, self, self->_pixels, Pixels);
	self->width = (_t1 = self->_pixels->width, self->frameWidth = AS3_UINT(_t1), _t1);
	self->height = (_t2 = self->_pixels->height, self->frameHeight = AS3_UINT(_t2), _t2);
	V_FlxSprite_resetHelpers(self);
}

/**
 * Set <code>facing</code> using <code>FlxSprite.LEFT</code>,<code>RIGHT</code>,
 * <code>UP</code>, and <code>DOWN</code> to take advantage of
 * flipped sprites and/or just track player orientation more easily.
 */
uint32_t FlxSprite_get_facing(FlxSprite *self)
{
	AS3_SELF(self);
	return self->_facing;
	return 0;
}

/**
 * @private
 */
void FlxSprite_set_facing(FlxSprite *self, uint32_t Direction)
{
	AS3_SELF(self);
	if (self->_facing != Direction) {
		self->dirty = true;
	}
	self->_facing = Direction;
}

/**
 * Set <code>alpha</code> to a number between 0 and 1 to change the opacity of the sprite.
 */
Number FlxSprite_get_alpha(FlxSprite *self)
{
	AS3_SELF(self);
	return self->_alpha;
	return NAN;
}

/**
 * @private
 */
void FlxSprite_set_alpha(FlxSprite *self, Number Alpha)
{
	AS3_SELF(self);
	if (Alpha > 1) {
		Alpha = 1;
	}
	if (Alpha < 0) {
		Alpha = 0;
	}
	if (Alpha == self->_alpha) {
		return;
	}
	self->_alpha = Alpha;
	if (((self->_alpha != 1)) || (((int64_t)self->_color != (int64_t)0x00ffffff))) {
		AS3_STORE_FIELD(ColorTransform *, self, self->_colorTransform, as3_copy((ColorTransform[]){{((AS3_SAR((int32_t)(self->_color), 16)) * 0.00392), (((AS3_SAR((int32_t)(self->_color), 8) & 0xff)) * 0.00392), ((((int32_t)(self->_color) & 0xff)) * 0.00392), self->_alpha, 0, 0, 0, 0}}, sizeof(ColorTransform)));
	} else {
		AS3_STORE_FIELD(ColorTransform *, self, self->_colorTransform, NULL);
	}
	self->dirty = true;
}

/**
 * Set <code>color</code> to a number in this format: 0xRRGGBB.
 * <code>color</code> IGNORES ALPHA.  To change the opacity use <code>alpha</code>.
 * Tints the whole sprite to be this color (similar to OpenGL vertex colors).
 */
uint32_t FlxSprite_get_color(FlxSprite *self)
{
	AS3_SELF(self);
	return self->_color;
	return 0;
}

/**
 * @private
 */
void FlxSprite_set_color(FlxSprite *self, uint32_t Color)
{
	Number _t1;
	AS3_SELF(self);
	_t1 = ((int32_t)(Color) & 0x00ffffff), Color = AS3_UINT(_t1), _t1;
	if (self->_color == Color) {
		return;
	}
	self->_color = Color;
	if (((self->_alpha != 1)) || (((int64_t)self->_color != (int64_t)0x00ffffff))) {
		AS3_STORE_FIELD(ColorTransform *, self, self->_colorTransform, as3_copy((ColorTransform[]){{((AS3_SAR((int32_t)(self->_color), 16)) * 0.00392), (((AS3_SAR((int32_t)(self->_color), 8) & 0xff)) * 0.00392), ((((int32_t)(self->_color) & 0xff)) * 0.00392), self->_alpha, 0, 0, 0, 0}}, sizeof(ColorTransform)));
	} else {
		AS3_STORE_FIELD(ColorTransform *, self, self->_colorTransform, NULL);
	}
	self->dirty = true;
}

/**
 * Tell the sprite to change to a specific frame of animation.
 *
 * @param	Frame	The frame you want to display.
 */
uint32_t FlxSprite_get_frame(FlxSprite *self)
{
	AS3_SELF(self);
	return self->_curIndex;
	return 0;
}

/**
 * @private
 */
void FlxSprite_set_frame(FlxSprite *self, uint32_t Frame)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(FlxAnim *, self, self->_curAnim, NULL);
	self->_curIndex = Frame;
	self->dirty = true;
}

/**
 * Check and see if this object is currently on screen.
 * Differs from <code>FlxObject</code>'s implementation
 * in that it takes the actual graphic into account,
 * not just the hitbox or bounding box or whatever.
 *
 * @param	Camera		Specify which game camera you want.  If null getScreenXY() will just grab the first global camera.
 *
 * @return	Whether the object is on screen or not.
 */
bool FlxSprite_onScreen(FlxSprite *self, FlxCamera *Camera)
{
	Number halfWidth = NAN;
	Number halfHeight = NAN;
	Number absScaleX = NAN;
	Number absScaleY = NAN;
	Number radius = NAN;
	AS3_SELF(self);
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	FlxObject_getScreenXY((FlxObject *)self, self->_point, Camera);
	AS3_NN(FlxPoint *, self->_point)->x = (AS3_NN(FlxPoint *, self->_point)->x - AS3_NN(FlxPoint *, self->offset)->x);
	AS3_NN(FlxPoint *, self->_point)->y = (AS3_NN(FlxPoint *, self->_point)->y - AS3_NN(FlxPoint *, self->offset)->y);
	if ((((((self->angle == 0)) || ((self->_bakedRotation > 0)))) && ((AS3_NN(FlxPoint *, self->scale)->x == 1))) && ((AS3_NN(FlxPoint *, self->scale)->y == 1))) {
		return (((((((AS3_NN(FlxPoint *, self->_point)->x + self->frameWidth) > 0)) && ((AS3_NN(FlxPoint *, self->_point)->x < AS3_NN(FlxCamera *, Camera)->width))) && (((AS3_NN(FlxPoint *, self->_point)->y + self->frameHeight) > 0))) && ((AS3_NN(FlxPoint *, self->_point)->y < AS3_NN(FlxCamera *, Camera)->height))));
	}
	halfWidth = ((Number)self->frameWidth / 2);
	halfHeight = ((Number)self->frameHeight / 2);
	absScaleX = (((AS3_NN(FlxPoint *, self->scale)->x > 0)) ? AS3_NN(FlxPoint *, self->scale)->x : (-(AS3_NN(FlxPoint *, self->scale)->x)));
	absScaleY = (((AS3_NN(FlxPoint *, self->scale)->y > 0)) ? AS3_NN(FlxPoint *, self->scale)->y : (-(AS3_NN(FlxPoint *, self->scale)->y)));
	radius = (Math_sqrt(((halfWidth * halfWidth) + (halfHeight * halfHeight))) * ((((absScaleX >= absScaleY)) ? absScaleX : absScaleY)));
	AS3_NN(FlxPoint *, self->_point)->x += halfWidth;
	AS3_NN(FlxPoint *, self->_point)->y += halfHeight;
	return (((((((AS3_NN(FlxPoint *, self->_point)->x + radius) > 0)) && (((AS3_NN(FlxPoint *, self->_point)->x - radius) < AS3_NN(FlxCamera *, Camera)->width))) && (((AS3_NN(FlxPoint *, self->_point)->y + radius) > 0))) && (((AS3_NN(FlxPoint *, self->_point)->y - radius) < AS3_NN(FlxCamera *, Camera)->height))));
	return false;
}

/**
 * Checks to see if a point in 2D world space overlaps this <code>FlxSprite</code> object's current displayed pixels.
 * This check is ALWAYS made in screen space, and always takes scroll factors into account.
 *
 * @param	Point		The point in world space you want to check.
 * @param	Mask		Used in the pixel hit test to determine what counts as solid.
 * @param	Camera		Specify which game camera you want.  If null getScreenXY() will just grab the first global camera.
 *
 * @return	Whether or not the point overlaps this object.
 */
bool FlxSprite_pixelsOverlapPoint(FlxSprite *self, FlxPoint *Point, uint32_t Mask, FlxCamera *Camera)
{
	AS3_SELF(self);
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	FlxObject_getScreenXY((FlxObject *)self, self->_point, Camera);
	AS3_NN(FlxPoint *, self->_point)->x = (AS3_NN(FlxPoint *, self->_point)->x - AS3_NN(FlxPoint *, self->offset)->x);
	AS3_NN(FlxPoint *, self->_point)->y = (AS3_NN(FlxPoint *, self->_point)->y - AS3_NN(FlxPoint *, self->offset)->y);
	self->_flashPoint->x = (((AS3_NN(FlxPoint *, Point)->x - AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->x)) - AS3_NN(FlxPoint *, self->_point)->x);
	self->_flashPoint->y = (((AS3_NN(FlxPoint *, Point)->y - AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->y)) - AS3_NN(FlxPoint *, self->_point)->y);
	return BitmapData_hitTest((BitmapData *)self->framePixels, (*self->_flashPointZero), Mask, (*self->_flashPoint));
	return false;
}

/**
 * Internal function to update the current animation frame.
 */
void FlxSprite_calcFrame(FlxSprite *self)
{
	uint32_t indexX = 0;
	uint32_t indexY = 0;
	uint32_t widthHelper = 0;
	Number _t1;
	AS3_SELF(self);
	indexX = AS3_UINT(((Number)self->_curIndex * self->frameWidth));
	indexY = 0;
	/* Handle sprite sheets */
	widthHelper = AS3_UINT(((self->_flipped != 0) ? (Number)(self->_flipped) : self->_pixels->width));
	if (indexX >= widthHelper) {
		indexY = AS3_UINT(((Number)(AS3_UINT(((Number)indexX / widthHelper))) * self->frameHeight));
		_t1 = as3_mod(indexX, widthHelper), indexX = AS3_UINT(_t1), _t1;
	}
	/* handle reversed sprites */
	if ((self->_flipped != 0) && ((self->_facing == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))))) {
		indexX = (uint32_t)(((int64_t)((int64_t)(((int32_t)((uint32_t)(int32_t)(self->_flipped) << (1 & 31)))) - indexX) - self->frameWidth));
	}
	/* Update display bitmap */
	self->_flashRect->x = (Number)(indexX);
	self->_flashRect->y = (Number)(indexY);
	BitmapData_copyPixels((BitmapData *)self->framePixels, (const BitmapData *)self->_pixels, (*self->_flashRect), (*self->_flashPointZero), false);
	self->_flashRect->x = (self->_flashRect->y = 0);
	if (self->_colorTransform != NULL) {
		BitmapData_colorTransform((BitmapData *)self->framePixels, (*self->_flashRect), (const ColorTransform *)self->_colorTransform);
	}
	if (!any_is_null(self->_callback)) {
		any_callv(self->_callback, 3, (Any[]){any_str(((((self->_curAnim != NULL)) ? (AS3_NN(FlxAnim *, self->_curAnim)->name) : NULL))), any_num(self->_curFrame), any_num(self->_curIndex)});
	}
	self->dirty = false;
}

bool FlxSprite_inited;
void FlxSprite_static_init(void)
{
	if (FlxSprite_inited)
		return;
	FlxSprite_inited = true;
	FlxObject_static_init();
}
