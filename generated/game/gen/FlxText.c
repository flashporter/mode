/* org/flixel/FlxText.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxText_gvt = {
	.FlxBasic_destroy = (void *)FlxText_destroy,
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
	.FlxSprite_get_color = (void *)FlxText_get_color,
	.FlxSprite_set_color = (void *)FlxText_set_color,
	.FlxSprite_calcFrame = (void *)FlxText_calcFrame,
};
static const As3GcRef FlxText_gcRefs[] = {
	{(uint16_t)offsetof(FlxText, cameras), 0},
	{(uint16_t)offsetof(FlxText, velocity), 0},
	{(uint16_t)offsetof(FlxText, acceleration), 0},
	{(uint16_t)offsetof(FlxText, drag), 0},
	{(uint16_t)offsetof(FlxText, maxVelocity), 0},
	{(uint16_t)offsetof(FlxText, scrollFactor), 0},
	{(uint16_t)offsetof(FlxText, _point), 0},
	{(uint16_t)offsetof(FlxText, _rect), 0},
	{(uint16_t)offsetof(FlxText, last), 0},
	{(uint16_t)offsetof(FlxText, path), 0},
	{(uint16_t)offsetof(FlxText, origin), 0},
	{(uint16_t)offsetof(FlxText, offset), 0},
	{(uint16_t)offsetof(FlxText, scale), 0},
	{(uint16_t)offsetof(FlxText, blend), 0},
	{(uint16_t)offsetof(FlxText, framePixels), 0},
	{(uint16_t)offsetof(FlxText, _animations), 0},
	{(uint16_t)offsetof(FlxText, _curAnim), 0},
	{(uint16_t)offsetof(FlxText, _callback), 1},
	{(uint16_t)offsetof(FlxText, _pixels), 0},
	{(uint16_t)offsetof(FlxText, _flashPoint), 0},
	{(uint16_t)offsetof(FlxText, _flashRect), 0},
	{(uint16_t)offsetof(FlxText, _flashRect2), 0},
	{(uint16_t)offsetof(FlxText, _flashPointZero), 0},
	{(uint16_t)offsetof(FlxText, _colorTransform), 0},
	{(uint16_t)offsetof(FlxText, _matrix), 0},
	{(uint16_t)offsetof(FlxText, _textField), 0},
};
const As3Class FlxText_class = {
	"FlxText", &FlxSprite_class, NULL,
	.gvt = &FlxText_gvt,
	.gcRefs = FlxText_gcRefs,
	.gcRefCount = 26,
};

FlxText *FlxText_new(Number X, Number Y, uint32_t Width, const char *Text, bool EmbeddedFont)
{
	if (!FlxText_inited)
		FlxText_static_init();
	FlxText *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxText_class;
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
	FlxText_ctor(self, X, Y, Width, Text, EmbeddedFont);
	return self;
}

/**
 * Creates a new <code>FlxText</code> object at the specified position.
 *
 * @param	X				The X position of the text.
 * @param	Y				The Y position of the text.
 * @param	Width			The width of the text object (height is determined automatically).
 * @param	Text			The actual text you would like to display initially.
 * @param	EmbeddedFont	Whether this text field uses embedded fonts or nto
 */
void FlxText_ctor(FlxText *self, Number X, Number Y, uint32_t Width, const char *Text, bool EmbeddedFont)
{
	TextFormat *format = NULL;
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	FlxSprite_makeGraphic((FlxSprite *)self, Width, 1, 0, false, NULL);
	if (Text == NULL) {
		Text = "";
	}
	AS3_STORE_FIELD(TextField *, self, self->_textField, TextField_new());
	V_DisplayObject_set_width(self->_textField, (Number)(Width));
	AS3_NN(TextField *, self->_textField)->embedFonts = EmbeddedFont;
	AS3_NN(TextField *, self->_textField)->selectable = false;
	AS3_NN(TextField *, self->_textField)->sharpness = 100;
	TextField_set_multiline(self->_textField, true);
	TextField_set_wordWrap(self->_textField, true);
	TextField_set_text(self->_textField, Text);
	format = TextFormat_new("system", any_num(8), any_num(0xffffff), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, NULL, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL));
	TextField_set_defaultTextFormat(self->_textField, format);
	TextField_setTextFormat((TextField *)self->_textField, format, (-1), (-1));
	if (as3_strlen(AS3_NN(const char *, Text)) <= 0) {
		V_DisplayObject_set_height(self->_textField, 1);
	} else {
		V_DisplayObject_set_height(self->_textField, 10);
	}
	self->_regen = true;
	self->_shadow = 0;
	self->allowCollisions = FlxObject_NONE;
	V_FlxSprite_calcFrame(self);
}

/**
 * Clean up memory.
 */
void FlxText_destroy(FlxText *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(TextField *, self, self->_textField, NULL);
	SUPER(FlxSprite_destroy((FlxSprite *)self));
}

/**
 * You can use this if you have a lot of text parameters
 * to set instead of the individual properties.
 *
 * @param	Font		The name of the font face for the text display.
 * @param	Size		The size of the font (in pixels essentially).
 * @param	Color		The color of the text in traditional flash 0xRRGGBB format.
 * @param	Alignment	A string representing the desired alignment ("left,"right" or "center").
 * @param	ShadowColor	A uint representing the desired text shadow color in flash 0xRRGGBB format.
 *
 * @return	This FlxText instance (nice for chaining stuff together, if you're into that).
 */
FlxText *FlxText_setFormat(FlxText *self, const char *Font, Number Size, uint32_t Color, const char *Alignment, uint32_t ShadowColor)
{
	TextFormat *format = NULL;
	AS3_SELF(self);
	if (Font == NULL) {
		Font = "";
	}
	format = FlxText_dtfCopy((FlxText *)self);
	AS3_STORE_FIELD(const char *, AS3_NN(TextFormat *, format), AS3_NN(TextFormat *, format)->font, Font);
	AS3_STORE_WB_ANY(AS3_NN(TextFormat *, format)->size, any_num(Size));
	AS3_STORE_WB_ANY(AS3_NN(TextFormat *, format)->color, any_num(Color));
	AS3_STORE_FIELD(const char *, AS3_NN(TextFormat *, format), AS3_NN(TextFormat *, format)->align, Alignment);
	TextField_set_defaultTextFormat(self->_textField, format);
	TextField_setTextFormat((TextField *)self->_textField, format, (-1), (-1));
	self->_shadow = ShadowColor;
	self->_regen = true;
	V_FlxSprite_calcFrame(self);
	return self;
	return NULL;
}

/**
 * The text being displayed.
 */
const char *FlxText_get_text(FlxText *self)
{
	AS3_SELF(self);
	return TextField_get_text(self->_textField);
	return NULL;
}

/**
 * @private
 */
void FlxText_set_text(FlxText *self, const char *Text)
{
	const char *ot = NULL;
	AS3_SELF(self);
	ot = TextField_get_text(self->_textField);
	TextField_set_text(self->_textField, Text);
	if (!as3_streq(TextField_get_text(self->_textField), ot)) {
		self->_regen = true;
		V_FlxSprite_calcFrame(self);
	}
}

/**
 * The size of the text being displayed.
 */
Number FlxText_get_size(FlxText *self)
{
	AS3_SELF(self);
	return any_to_num(any_as_prim(AS3_NN(TextFormat *, TextField_get_defaultTextFormat(self->_textField))->size, 'n'));
	return NAN;
}

/**
 * @private
 */
void FlxText_set_size(FlxText *self, Number Size)
{
	TextFormat *format = NULL;
	AS3_SELF(self);
	format = FlxText_dtfCopy((FlxText *)self);
	AS3_STORE_WB_ANY(AS3_NN(TextFormat *, format)->size, any_num(Size));
	TextField_set_defaultTextFormat(self->_textField, format);
	TextField_setTextFormat((TextField *)self->_textField, format, (-1), (-1));
	self->_regen = true;
	V_FlxSprite_calcFrame(self);
}

/**
 * The color of the text being displayed.
 */
uint32_t FlxText_get_color(FlxText *self)
{
	AS3_SELF(self);
	return AS3_UINT(any_to_num(any_as_prim(AS3_NN(TextFormat *, TextField_get_defaultTextFormat(self->_textField))->color, 'u')));
	return 0;
}

/**
 * @private
 */
void FlxText_set_color(FlxText *self, uint32_t Color)
{
	TextFormat *format = NULL;
	AS3_SELF(self);
	format = FlxText_dtfCopy((FlxText *)self);
	AS3_STORE_WB_ANY(AS3_NN(TextFormat *, format)->color, any_num(Color));
	TextField_set_defaultTextFormat(self->_textField, format);
	TextField_setTextFormat((TextField *)self->_textField, format, (-1), (-1));
	self->_regen = true;
	V_FlxSprite_calcFrame(self);
}

/**
 * The font used for this text.
 */
const char *FlxText_get_font(FlxText *self)
{
	AS3_SELF(self);
	return AS3_NN(TextFormat *, TextField_get_defaultTextFormat(self->_textField))->font;
	return NULL;
}

/**
 * @private
 */
void FlxText_set_font(FlxText *self, const char *Font)
{
	TextFormat *format = NULL;
	AS3_SELF(self);
	format = FlxText_dtfCopy((FlxText *)self);
	AS3_STORE_FIELD(const char *, AS3_NN(TextFormat *, format), AS3_NN(TextFormat *, format)->font, Font);
	TextField_set_defaultTextFormat(self->_textField, format);
	TextField_setTextFormat((TextField *)self->_textField, format, (-1), (-1));
	self->_regen = true;
	V_FlxSprite_calcFrame(self);
}

/**
 * The alignment of the font ("left", "right", or "center").
 */
const char *FlxText_get_alignment(FlxText *self)
{
	AS3_SELF(self);
	return AS3_NN(TextFormat *, TextField_get_defaultTextFormat(self->_textField))->align;
	return NULL;
}

/**
 * @private
 */
void FlxText_set_alignment(FlxText *self, const char *Alignment)
{
	TextFormat *format = NULL;
	AS3_SELF(self);
	format = FlxText_dtfCopy((FlxText *)self);
	AS3_STORE_FIELD(const char *, AS3_NN(TextFormat *, format), AS3_NN(TextFormat *, format)->align, Alignment);
	TextField_set_defaultTextFormat(self->_textField, format);
	TextField_setTextFormat((TextField *)self->_textField, format, (-1), (-1));
	V_FlxSprite_calcFrame(self);
}

/**
 * The color of the text shadow in 0xAARRGGBB hex format.
 */
uint32_t FlxText_get_shadow(FlxText *self)
{
	AS3_SELF(self);
	return self->_shadow;
	return 0;
}

/**
 * @private
 */
void FlxText_set_shadow(FlxText *self, uint32_t Color)
{
	AS3_SELF(self);
	self->_shadow = Color;
	V_FlxSprite_calcFrame(self);
}

/**
 * Internal function to update the current animation frame.
 */
void FlxText_calcFrame(FlxText *self)
{
	uint32_t i = 0;
	uint32_t nl = 0;
	TextFormat *format = NULL;
	TextFormat *formatAdjusted = NULL;
	Number _t1;
	Number _t2;
	AS3_SELF(self);
	if (self->_regen) {
		/* Need to generate a new buffer to store the text graphic */
		i = 0;
		nl = AS3_UINT(TextField_get_numLines(self->_textField));
		self->height = 0;
		while (i < nl) {
			self->height += AS3_NN(TextLineMetrics *, TextField_getLineMetrics((TextField *)self->_textField, (int32_t)(i++)))->height;
		}
		self->height += 4;
		/* account for 2px gutter on top and bottom */
		AS3_STORE_FIELD(BitmapData *, self, self->_pixels, BitmapData_new(AS3_INT(self->width), AS3_INT(self->height), true, 0));
		self->frameHeight = AS3_UINT(self->height);
		V_DisplayObject_set_height(self->_textField, (self->height * 1.2));
		self->_flashRect->x = 0;
		self->_flashRect->y = 0;
		self->_flashRect->width = self->width;
		self->_flashRect->height = self->height;
		self->_regen = false;
	} else {
		/* Else just clear the old buffer before redrawing the text */
		BitmapData_fillRect((BitmapData *)self->_pixels, (*self->_flashRect), 0);
	}
	if ((((self->_textField != NULL)) && ((TextField_get_text(self->_textField) != NULL))) && ((as3_strlen(AS3_NN(const char *, TextField_get_text(self->_textField))) > 0))) {
		/* Now that we've cleared a buffer, we need to actually render the text to it */
		format = TextField_get_defaultTextFormat(self->_textField);
		formatAdjusted = format;
		Matrix_identity((Matrix *)self->_matrix);
		/* If it's a single, centered line of text, we center it ourselves so it doesn't blur to hell */
		if ((as3_streq(AS3_NN(TextFormat *, format)->align, "center")) && ((TextField_get_numLines(self->_textField) == 1))) {
			formatAdjusted = TextFormat_new(AS3_NN(TextFormat *, format)->font, AS3_NN(TextFormat *, format)->size, AS3_NN(TextFormat *, format)->color, any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, "left", any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL));
			TextField_setTextFormat((TextField *)self->_textField, formatAdjusted, (-1), (-1));
			_t2 = as3_floor(((Number)((_t1 = self->width, (_t1 - AS3_NN(TextLineMetrics *, TextField_getLineMetrics((TextField *)self->_textField, 0))->width))) / 2)), Matrix_translate((Matrix *)self->_matrix, _t2, 0);
		}
		/* Render a single pixel shadow beneath the text */
		if ((int64_t)self->_shadow > (int64_t)0) {
			TextField_setTextFormat((TextField *)self->_textField, TextFormat_new(AS3_NN(TextFormat *, formatAdjusted)->font, AS3_NN(TextFormat *, formatAdjusted)->size, any_num(self->_shadow), any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, AS3_NN(TextFormat *, formatAdjusted)->align, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL)), (-1), (-1));
			Matrix_translate((Matrix *)self->_matrix, 1, 1);
			DisplayObject_drawOnto((DisplayObject *)self->_textField, self->_pixels, true, self->_matrix, true, self->_colorTransform, NULL, NULL, false);
			Matrix_translate((Matrix *)self->_matrix, (-1), (-1));
			TextField_setTextFormat((TextField *)self->_textField, TextFormat_new(AS3_NN(TextFormat *, formatAdjusted)->font, AS3_NN(TextFormat *, formatAdjusted)->size, AS3_NN(TextFormat *, formatAdjusted)->color, any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, AS3_NN(TextFormat *, formatAdjusted)->align, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL)), (-1), (-1));
		}
		/* Actually draw the text onto the buffer */
		DisplayObject_drawOnto((DisplayObject *)self->_textField, self->_pixels, true, self->_matrix, true, self->_colorTransform, NULL, NULL, false);
		TextField_setTextFormat((TextField *)self->_textField, TextFormat_new(AS3_NN(TextFormat *, format)->font, AS3_NN(TextFormat *, format)->size, AS3_NN(TextFormat *, format)->color, any_obj(NULL), any_obj(NULL), any_obj(NULL), NULL, NULL, AS3_NN(TextFormat *, format)->align, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL)), (-1), (-1));
	}
	/* Finally, update the visible pixels */
	if ((((self->framePixels == NULL)) || ((self->framePixels->width != self->_pixels->width))) || ((self->framePixels->height != self->_pixels->height))) {
		AS3_STORE_FIELD(BitmapData *, self, self->framePixels, BitmapData_new(self->_pixels->width, self->_pixels->height, true, 0));
	}
	BitmapData_copyPixels((BitmapData *)self->framePixels, (const BitmapData *)self->_pixels, (*self->_flashRect), (*self->_flashPointZero), false);
}

/**
 * A helper function for updating the <code>TextField</code> that we use for rendering.
 *
 * @return	A writable copy of <code>TextField.defaultTextFormat</code>.
 */
TextFormat *FlxText_dtfCopy(FlxText *self)
{
	TextFormat *defaultTextFormat = NULL;
	AS3_SELF(self);
	defaultTextFormat = TextField_get_defaultTextFormat(self->_textField);
	return TextFormat_new(AS3_NN(TextFormat *, defaultTextFormat)->font, AS3_NN(TextFormat *, defaultTextFormat)->size, AS3_NN(TextFormat *, defaultTextFormat)->color, AS3_NN(TextFormat *, defaultTextFormat)->bold, AS3_NN(TextFormat *, defaultTextFormat)->italic, AS3_NN(TextFormat *, defaultTextFormat)->underline, AS3_NN(TextFormat *, defaultTextFormat)->url, AS3_NN(TextFormat *, defaultTextFormat)->target, AS3_NN(TextFormat *, defaultTextFormat)->align, any_obj(NULL), any_obj(NULL), any_obj(NULL), any_obj(NULL));
	return NULL;
}

bool FlxText_inited;
void FlxText_static_init(void)
{
	if (FlxText_inited)
		return;
	FlxText_inited = true;
	FlxSprite_static_init();
}
