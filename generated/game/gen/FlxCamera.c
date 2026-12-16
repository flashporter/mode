/* org/flixel/FlxCamera.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

uint32_t FlxCamera_STYLE_LOCKON = 0;
uint32_t FlxCamera_STYLE_PLATFORMER = 1;
uint32_t FlxCamera_STYLE_TOPDOWN = 2;
uint32_t FlxCamera_STYLE_TOPDOWN_TIGHT = 3;
uint32_t FlxCamera_SHAKE_BOTH_AXES = 0;
uint32_t FlxCamera_SHAKE_HORIZONTAL_ONLY = 1;
uint32_t FlxCamera_SHAKE_VERTICAL_ONLY = 2;
Number FlxCamera_defaultZoom = NAN;

static const GameVT FlxCamera_gvt = {
	.FlxBasic_destroy = (void *)FlxCamera_destroy,
	.FlxBasic_preUpdate = (void *)FlxBasic_preUpdate,
	.FlxBasic_update = (void *)FlxCamera_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxBasic_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
};
static const As3GcRef FlxCamera_gcRefs[] = {
	{(uint16_t)offsetof(FlxCamera, cameras), 0},
	{(uint16_t)offsetof(FlxCamera, target), 0},
	{(uint16_t)offsetof(FlxCamera, deadzone), 0},
	{(uint16_t)offsetof(FlxCamera, bounds), 0},
	{(uint16_t)offsetof(FlxCamera, scroll), 0},
	{(uint16_t)offsetof(FlxCamera, buffer), 0},
	{(uint16_t)offsetof(FlxCamera, screen), 0},
	{(uint16_t)offsetof(FlxCamera, _point), 0},
	{(uint16_t)offsetof(FlxCamera, _flashBitmap), 0},
	{(uint16_t)offsetof(FlxCamera, _flashSprite), 0},
	{(uint16_t)offsetof(FlxCamera, _flashRect), 0},
	{(uint16_t)offsetof(FlxCamera, _flashPoint), 0},
	{(uint16_t)offsetof(FlxCamera, _fxFlashComplete), 1},
	{(uint16_t)offsetof(FlxCamera, _fxFadeComplete), 1},
	{(uint16_t)offsetof(FlxCamera, _fxShakeComplete), 1},
	{(uint16_t)offsetof(FlxCamera, _fxShakeOffset), 0},
	{(uint16_t)offsetof(FlxCamera, _fill), 0},
};
const As3Class FlxCamera_class = {
	"FlxCamera", &FlxBasic_class, NULL,
	.gvt = &FlxCamera_gvt,
	.gcRefs = FlxCamera_gcRefs,
	.gcRefCount = 17,
};

FlxCamera *FlxCamera_new(int32_t X, int32_t Y, int32_t Width, int32_t Height, Number Zoom)
{
	FlxCamera *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxCamera_class;
	self->x = NAN;
	self->y = NAN;
	self->_zoom = NAN;
	self->_flashOffsetX = NAN;
	self->_flashOffsetY = NAN;
	self->_fxFlashDuration = NAN;
	AS3_STORE_WB_ANY(self->_fxFlashComplete, ANY_NULL);
	self->_fxFlashAlpha = NAN;
	self->_fxFadeDuration = NAN;
	AS3_STORE_WB_ANY(self->_fxFadeComplete, ANY_NULL);
	self->_fxFadeAlpha = NAN;
	self->_fxShakeIntensity = NAN;
	self->_fxShakeDuration = NAN;
	AS3_STORE_WB_ANY(self->_fxShakeComplete, ANY_NULL);
	FlxCamera_ctor(self, X, Y, Width, Height, Zoom);
	return self;
}

/**
 * Instantiates a new camera at the specified location, with the specified size and zoom level.
 *
 * @param X			X location of the camera's display in pixels. Uses native, 1:1 resolution, ignores zoom.
 * @param Y			Y location of the camera's display in pixels. Uses native, 1:1 resolution, ignores zoom.
 * @param Width		The width of the camera display in pixels.
 * @param Height	The height of the camera display in pixels.
 * @param Zoom		The initial zoom level of the camera.  A zoom level of 2 will make all pixels display at 2x resolution.
 */
void FlxCamera_ctor(FlxCamera *self, int32_t X, int32_t Y, int32_t Width, int32_t Height, Number Zoom)
{
	SUPER(FlxBasic_ctor((FlxBasic *)self));
	self->x = X;
	self->y = Y;
	self->width = AS3_UINT(Width);
	self->height = AS3_UINT(Height);
	AS3_STORE_FIELD(FlxObject *, self, self->target, NULL);
	AS3_STORE_FIELD(FlxRect *, self, self->deadzone, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->scroll, FlxPoint_new(0, 0));
	AS3_STORE_FIELD(FlxPoint *, self, self->_point, FlxPoint_new(0, 0));
	AS3_STORE_FIELD(FlxRect *, self, self->bounds, NULL);
	AS3_STORE_FIELD(FlxSprite *, self, self->screen, FlxSprite_new(0, 0, NULL));
	FlxSprite_makeGraphic((FlxSprite *)self->screen, self->width, self->height, 0, true, NULL);
	FlxSprite_setOriginToCorner((FlxSprite *)self->screen);
	AS3_STORE_FIELD(BitmapData *, self, self->buffer, FlxSprite_get_pixels(self->screen));
	self->bgColor = FlxG_get_bgColor();
	self->_color = AS3_UINT(0xffffff);
	AS3_STORE_FIELD(Bitmap *, self, self->_flashBitmap, Bitmap_new(self->buffer, "auto", false));
	AS3_NN(Bitmap *, self->_flashBitmap)->x = ((-(Number)self->width) * 0.5);
	AS3_NN(Bitmap *, self->_flashBitmap)->y = ((-(Number)self->height) * 0.5);
	AS3_STORE_FIELD(Sprite *, self, self->_flashSprite, Sprite_new());
	FlxCamera_set_zoom((FlxCamera *)self, Zoom);
	/* sets the scale of flash sprite, which in turn loads flashoffset values */
	self->_flashOffsetX = ((self->width * 0.5) * FlxCamera_get_zoom(self));
	self->_flashOffsetY = ((self->height * 0.5) * FlxCamera_get_zoom(self));
	AS3_NN(Sprite *, self->_flashSprite)->x = (self->x + self->_flashOffsetX);
	AS3_NN(Sprite *, self->_flashSprite)->y = (self->y + self->_flashOffsetY);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)self->_flashSprite, (DisplayObject *)self->_flashBitmap);
	AS3_STORE_FIELD(Rectangle *, self, self->_flashRect, Rectangle_alloc(0, 0, (Number)(self->width), (Number)(self->height)));
	AS3_STORE_FIELD(Point *, self, self->_flashPoint, Point_alloc(0, 0));
	self->_fxFlashColor = 0;
	self->_fxFlashDuration = 0.0;
	AS3_STORE_WB_ANY(self->_fxFlashComplete, any_obj(NULL));
	self->_fxFlashAlpha = 0.0;
	self->_fxFadeColor = 0;
	self->_fxFadeDuration = 0.0;
	AS3_STORE_WB_ANY(self->_fxFadeComplete, any_obj(NULL));
	self->_fxFadeAlpha = 0.0;
	self->_fxShakeIntensity = 0.0;
	self->_fxShakeDuration = 0.0;
	AS3_STORE_WB_ANY(self->_fxShakeComplete, any_obj(NULL));
	AS3_STORE_FIELD(FlxPoint *, self, self->_fxShakeOffset, FlxPoint_new(0, 0));
	self->_fxShakeDirection = 0;
	AS3_STORE_FIELD(BitmapData *, self, self->_fill, BitmapData_new((int32_t)(self->width), (int32_t)(self->height), true, 0));
}

/**
 * Clean up memory.
 */
void FlxCamera_destroy(FlxCamera *self)
{
	AS3_SELF(self);
	V_FlxBasic_destroy(self->screen);
	AS3_STORE_FIELD(FlxSprite *, self, self->screen, NULL);
	AS3_STORE_FIELD(FlxObject *, self, self->target, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->scroll, NULL);
	AS3_STORE_FIELD(FlxRect *, self, self->deadzone, NULL);
	AS3_STORE_FIELD(FlxRect *, self, self->bounds, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->buffer, NULL);
	AS3_STORE_FIELD(Bitmap *, self, self->_flashBitmap, NULL);
	AS3_STORE_FIELD(Rectangle *, self, self->_flashRect, NULL);
	AS3_STORE_FIELD(Point *, self, self->_flashPoint, NULL);
	AS3_STORE_WB_ANY(self->_fxFlashComplete, any_obj(NULL));
	AS3_STORE_WB_ANY(self->_fxFadeComplete, any_obj(NULL));
	AS3_STORE_WB_ANY(self->_fxShakeComplete, any_obj(NULL));
	AS3_STORE_FIELD(FlxPoint *, self, self->_fxShakeOffset, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->_fill, NULL);
}

/**
 * Updates the camera scroll as well as special effects like screen-shake or fades.
 */
void FlxCamera_update(FlxCamera *self)
{
	Number edge = NAN;
	Number targetX = NAN;
	Number targetY = NAN;
	FlxPoint *_t1;
	FlxPoint *_t2;
	AS3_SELF(self);
	/* Either follow the object closely, */
	/* or doublecheck our deadzone and update accordingly. */
	if (self->target != NULL) {
		if (self->deadzone == NULL) {
			FlxCamera_focusOn((FlxCamera *)self, FlxObject_getMidpoint((FlxObject *)self->target, self->_point));
		} else {
			targetX = (AS3_NN(FlxObject *, self->target)->x + ((((AS3_NN(FlxObject *, self->target)->x > 0)) ? 0.0000001 : (-0.0000001))));
			targetY = (AS3_NN(FlxObject *, self->target)->y + ((((AS3_NN(FlxObject *, self->target)->y > 0)) ? 0.0000001 : (-0.0000001))));
			edge = (targetX - AS3_NN(FlxRect *, self->deadzone)->x);
			if (AS3_NN(FlxPoint *, self->scroll)->x > edge) {
				AS3_NN(FlxPoint *, self->scroll)->x = edge;
			}
			edge = (((targetX + AS3_NN(FlxObject *, self->target)->width) - AS3_NN(FlxRect *, self->deadzone)->x) - AS3_NN(FlxRect *, self->deadzone)->width);
			if (AS3_NN(FlxPoint *, self->scroll)->x < edge) {
				AS3_NN(FlxPoint *, self->scroll)->x = edge;
			}
			edge = (targetY - AS3_NN(FlxRect *, self->deadzone)->y);
			if (AS3_NN(FlxPoint *, self->scroll)->y > edge) {
				AS3_NN(FlxPoint *, self->scroll)->y = edge;
			}
			edge = (((targetY + AS3_NN(FlxObject *, self->target)->height) - AS3_NN(FlxRect *, self->deadzone)->y) - AS3_NN(FlxRect *, self->deadzone)->height);
			if (AS3_NN(FlxPoint *, self->scroll)->y < edge) {
				AS3_NN(FlxPoint *, self->scroll)->y = edge;
			}
		}
	}
	/* Make sure we didn't go outside the camera's bounds */
	if (self->bounds != NULL) {
		if (AS3_NN(FlxPoint *, self->scroll)->x < FlxRect_get_left(self->bounds)) {
			AS3_NN(FlxPoint *, self->scroll)->x = FlxRect_get_left(self->bounds);
		}
		if (AS3_NN(FlxPoint *, self->scroll)->x > (FlxRect_get_right(self->bounds) - self->width)) {
			AS3_NN(FlxPoint *, self->scroll)->x = (FlxRect_get_right(self->bounds) - self->width);
		}
		if (AS3_NN(FlxPoint *, self->scroll)->y < FlxRect_get_top(self->bounds)) {
			AS3_NN(FlxPoint *, self->scroll)->y = FlxRect_get_top(self->bounds);
		}
		if (AS3_NN(FlxPoint *, self->scroll)->y > (FlxRect_get_bottom(self->bounds) - self->height)) {
			AS3_NN(FlxPoint *, self->scroll)->y = (FlxRect_get_bottom(self->bounds) - self->height);
		}
	}
	/* Update the "flash" special effect */
	if (self->_fxFlashAlpha > 0.0) {
		self->_fxFlashAlpha -= ((Number)FlxG_elapsed / self->_fxFlashDuration);
		if (((self->_fxFlashAlpha <= 0)) && (!any_is_null(self->_fxFlashComplete))) {
			any_callv(self->_fxFlashComplete, 0, NULL);
		}
	}
	/* Update the "fade" special effect */
	if (((self->_fxFadeAlpha > 0.0)) && ((self->_fxFadeAlpha < 1.0))) {
		self->_fxFadeAlpha += ((Number)FlxG_elapsed / self->_fxFadeDuration);
		if (self->_fxFadeAlpha >= 1.0) {
			self->_fxFadeAlpha = 1.0;
			if (!any_is_null(self->_fxFadeComplete)) {
				any_callv(self->_fxFadeComplete, 0, NULL);
			}
		}
	}
	/* Update the "shake" special effect */
	if (self->_fxShakeDuration > 0) {
		self->_fxShakeDuration -= FlxG_elapsed;
		if (self->_fxShakeDuration <= 0) {
			FlxPoint_make((FlxPoint *)self->_fxShakeOffset, 0, 0);
			if (!any_is_null(self->_fxShakeComplete)) {
				any_callv(self->_fxShakeComplete, 0, NULL);
			}
		} else {
			if (((self->_fxShakeDirection == FlxCamera_SHAKE_BOTH_AXES)) || ((self->_fxShakeDirection == FlxCamera_SHAKE_HORIZONTAL_ONLY))) {
				_t1 = self->_fxShakeOffset, AS3_NN(FlxPoint *, _t1)->x = ((((((FlxG_random() * self->_fxShakeIntensity) * self->width) * 2) - (self->_fxShakeIntensity * self->width))) * self->_zoom);
			}
			if (((self->_fxShakeDirection == FlxCamera_SHAKE_BOTH_AXES)) || ((self->_fxShakeDirection == FlxCamera_SHAKE_VERTICAL_ONLY))) {
				_t2 = self->_fxShakeOffset, AS3_NN(FlxPoint *, _t2)->y = ((((((FlxG_random() * self->_fxShakeIntensity) * self->height) * 2) - (self->_fxShakeIntensity * self->height))) * self->_zoom);
			}
		}
	}
}

/**
 * Tells this camera object what <code>FlxObject</code> to track.
 *
 * @param	Target		The object you want the camera to track.  Set to null to not follow anything.
 * @param	Style		Leverage one of the existing "deadzone" presets.  If you use a custom deadzone, ignore this parameter and manually specify the deadzone after calling <code>follow()</code>.
 */
void FlxCamera_follow(FlxCamera *self, FlxObject *Target, uint32_t Style)
{
	Number helper = NAN;
	Number w = NAN;
	Number h = NAN;
	int _s1;
	uint32_t _t2;
	AS3_SELF(self);
	AS3_STORE_FIELD(FlxObject *, self, self->target, Target);
	_t2 = Style;
	_s1 = (_t2 == FlxCamera_STYLE_PLATFORMER) ? 0 : (_t2 == FlxCamera_STYLE_TOPDOWN) ? 1 : (_t2 == FlxCamera_STYLE_TOPDOWN_TIGHT) ? 2 : (_t2 == FlxCamera_STYLE_LOCKON) ? 3 : 4;
	switch (_s1) {
	case 0:
		w = ((Number)self->width / 8);
		h = ((Number)self->height / 3);
		AS3_STORE_FIELD(FlxRect *, self, self->deadzone, FlxRect_new(((Number)((self->width - w)) / 2), (((Number)((self->height - h)) / 2) - (h * 0.25)), w, h));
		break;
	case 1:
		helper = ((Number)(FlxU_max((Number)(self->width), (Number)(self->height))) / 4);
		AS3_STORE_FIELD(FlxRect *, self, self->deadzone, FlxRect_new(((Number)((self->width - helper)) / 2), ((Number)((self->height - helper)) / 2), helper, helper));
		break;
	case 2:
		helper = ((Number)(FlxU_max((Number)(self->width), (Number)(self->height))) / 8);
		AS3_STORE_FIELD(FlxRect *, self, self->deadzone, FlxRect_new(((Number)((self->width - helper)) / 2), ((Number)((self->height - helper)) / 2), helper, helper));
		break;
	case 3:
	case 4:
		AS3_STORE_FIELD(FlxRect *, self, self->deadzone, NULL);
		break;
		;
	}
}

/**
 * Move the camera focus to this location instantly.
 *
 * @param	Point		Where you want the camera to focus.
 */
void FlxCamera_focusOn(FlxCamera *self, FlxPoint *Point)
{
	AS3_SELF(self);
	AS3_NN(FlxPoint *, Point)->x += (((AS3_NN(FlxPoint *, Point)->x > 0)) ? 0.0000001 : (-0.0000001));
	AS3_NN(FlxPoint *, Point)->y += (((AS3_NN(FlxPoint *, Point)->y > 0)) ? 0.0000001 : (-0.0000001));
	FlxPoint_make((FlxPoint *)self->scroll, (AS3_NN(FlxPoint *, Point)->x - (self->width * 0.5)), (AS3_NN(FlxPoint *, Point)->y - (self->height * 0.5)));
}

/**
 * Specify the boundaries of the level or where the camera is allowed to move.
 *
 * @param	X				The smallest X value of your level (usually 0).
 * @param	Y				The smallest Y value of your level (usually 0).
 * @param	Width			The largest X value of your level (usually the level width).
 * @param	Height			The largest Y value of your level (usually the level height).
 * @param	UpdateWorld		Whether the global quad-tree's dimensions should be updated to match (default: false).
 */
void FlxCamera_setBounds(FlxCamera *self, Number X, Number Y, Number Width, Number Height, bool UpdateWorld)
{
	AS3_SELF(self);
	if (self->bounds == NULL) {
		AS3_STORE_FIELD(FlxRect *, self, self->bounds, FlxRect_new(0, 0, 0, 0));
	}
	FlxRect_make((FlxRect *)self->bounds, X, Y, Width, Height);
	if (UpdateWorld) {
		FlxRect_copyFrom((FlxRect *)FlxG_worldBounds, self->bounds);
	}
	V_FlxBasic_update(self);
}

/**
 * The screen is filled with this color and gradually returns to normal.
 *
 * @param	Color		The color you want to use.
 * @param	Duration	How long it takes for the flash to fade.
 * @param	OnComplete	A function you want to run when the flash finishes.
 * @param	Force		Force the effect to reset.
 */
void FlxCamera_flash(FlxCamera *self, uint32_t Color, Number Duration, Any OnComplete, bool Force)
{
	AS3_SELF(self);
	if (!Force && ((self->_fxFlashAlpha > 0.0))) {
		return;
	}
	self->_fxFlashColor = Color;
	if (Duration <= 0) {
		Duration = AS3_NUMBER_MIN_VALUE;
	}
	self->_fxFlashDuration = Duration;
	AS3_STORE_WB_ANY(self->_fxFlashComplete, OnComplete);
	self->_fxFlashAlpha = 1.0;
}

/**
 * The screen is gradually filled with this color.
 *
 * @param	Color		The color you want to use.
 * @param	Duration	How long it takes for the fade to finish.
 * @param	OnComplete	A function you want to run when the fade finishes.
 * @param	Force		Force the effect to reset.
 */
void FlxCamera_fade(FlxCamera *self, uint32_t Color, Number Duration, Any OnComplete, bool Force)
{
	AS3_SELF(self);
	if (!Force && ((self->_fxFadeAlpha > 0.0))) {
		return;
	}
	self->_fxFadeColor = Color;
	if (Duration <= 0) {
		Duration = AS3_NUMBER_MIN_VALUE;
	}
	self->_fxFadeDuration = Duration;
	AS3_STORE_WB_ANY(self->_fxFadeComplete, OnComplete);
	self->_fxFadeAlpha = AS3_NUMBER_MIN_VALUE;
}

/**
 * A simple screen-shake effect.
 *
 * @param	Intensity	Percentage of screen size representing the maximum distance that the screen can move while shaking.
 * @param	Duration	The length in seconds that the shaking effect should last.
 * @param	OnComplete	A function you want to run when the shake effect finishes.
 * @param	Force		Force the effect to reset (default = true, unlike flash() and fade()!).
 * @param	Direction	Whether to shake on both axes, just up and down, or just side to side (use class constants SHAKE_BOTH_AXES, SHAKE_VERTICAL_ONLY, or SHAKE_HORIZONTAL_ONLY).
 */
void FlxCamera_shake(FlxCamera *self, Number Intensity, Number Duration, Any OnComplete, bool Force, uint32_t Direction)
{
	AS3_SELF(self);
	if (!Force && ((((AS3_NN(FlxPoint *, self->_fxShakeOffset)->x != 0)) || ((AS3_NN(FlxPoint *, self->_fxShakeOffset)->y != 0))))) {
		return;
	}
	self->_fxShakeIntensity = Intensity;
	self->_fxShakeDuration = Duration;
	AS3_STORE_WB_ANY(self->_fxShakeComplete, OnComplete);
	self->_fxShakeDirection = Direction;
	FlxPoint_make((FlxPoint *)self->_fxShakeOffset, 0, 0);
}

/**
 * Just turns off all the camera effects instantly.
 */
void FlxCamera_stopFX(FlxCamera *self)
{
	AS3_SELF(self);
	self->_fxFlashAlpha = 0.0;
	self->_fxFadeAlpha = 0.0;
	self->_fxShakeDuration = 0;
	AS3_NN(Sprite *, self->_flashSprite)->x = (self->x + (self->width * 0.5));
	AS3_NN(Sprite *, self->_flashSprite)->y = (self->y + (self->height * 0.5));
}

/**
 * Copy the bounds, focus object, and deadzone info from an existing camera.
 *
 * @param	Camera	The camera you want to copy from.
 *
 * @return	A reference to this <code>FlxCamera</code> object.
 */
FlxCamera *FlxCamera_copyFrom(FlxCamera *self, FlxCamera *Camera)
{
	AS3_SELF(self);
	if (AS3_NN(FlxCamera *, Camera)->bounds == NULL) {
		AS3_STORE_FIELD(FlxRect *, self, self->bounds, NULL);
	} else {
		if (self->bounds == NULL) {
			AS3_STORE_FIELD(FlxRect *, self, self->bounds, FlxRect_new(0, 0, 0, 0));
		}
		FlxRect_copyFrom((FlxRect *)self->bounds, AS3_NN(FlxCamera *, Camera)->bounds);
	}
	AS3_STORE_FIELD(FlxObject *, self, self->target, AS3_NN(FlxCamera *, Camera)->target);
	if (self->target != NULL) {
		if (AS3_NN(FlxCamera *, Camera)->deadzone == NULL) {
			AS3_STORE_FIELD(FlxRect *, self, self->deadzone, NULL);
		} else {
			if (self->deadzone == NULL) {
				AS3_STORE_FIELD(FlxRect *, self, self->deadzone, FlxRect_new(0, 0, 0, 0));
			}
			FlxRect_copyFrom((FlxRect *)self->deadzone, AS3_NN(FlxCamera *, Camera)->deadzone);
		}
	}
	return self;
	return NULL;
}

/**
 * The zoom level of this camera. 1 = 1:1, 2 = 2x zoom, etc.
 */
Number FlxCamera_get_zoom(FlxCamera *self)
{
	AS3_SELF(self);
	return self->_zoom;
	return NAN;
}

/**
 * @private
 */
void FlxCamera_set_zoom(FlxCamera *self, Number Zoom)
{
	AS3_SELF(self);
	if (Zoom == 0) {
		self->_zoom = FlxCamera_defaultZoom;
	} else {
		self->_zoom = Zoom;
	}
	FlxCamera_setScale((FlxCamera *)self, self->_zoom, self->_zoom);
}

/**
 * The alpha value of this camera display (a Number between 0.0 and 1.0).
 */
Number FlxCamera_get_alpha(FlxCamera *self)
{
	AS3_SELF(self);
	return AS3_NN(Bitmap *, self->_flashBitmap)->alpha;
	return NAN;
}

/**
 * @private
 */
void FlxCamera_set_alpha(FlxCamera *self, Number Alpha)
{
	AS3_SELF(self);
	AS3_NN(Bitmap *, self->_flashBitmap)->alpha = Alpha;
}

/**
 * The angle of the camera display (in degrees).
 * Currently yields weird display results,
 * since cameras aren't nested in an extra display object yet.
 */
Number FlxCamera_get_angle(FlxCamera *self)
{
	AS3_SELF(self);
	return DisplayObject_get_rotation((DisplayObject *)self->_flashSprite);
	return NAN;
}

/**
 * @private
 */
void FlxCamera_set_angle(FlxCamera *self, Number Angle)
{
	AS3_SELF(self);
	DisplayObject_set_rotation((DisplayObject *)self->_flashSprite, Angle);
}

/**
 * The color tint of the camera display.
 */
uint32_t FlxCamera_get_color(FlxCamera *self)
{
	AS3_SELF(self);
	return self->_color;
	return 0;
}

/**
 * @private
 */
void FlxCamera_set_color(FlxCamera *self, uint32_t Color)
{
	ColorTransform *colorTransform = NULL;
	AS3_SELF(self);
	self->_color = Color;
	colorTransform = Transform_get_colorTransform(DisplayObject_get_transform((DisplayObject *)self->_flashBitmap));
	colorTransform->redMultiplier = ((AS3_SAR((int32_t)(self->_color), 16)) * 0.00392);
	colorTransform->greenMultiplier = (((AS3_SAR((int32_t)(self->_color), 8) & 0xff)) * 0.00392);
	colorTransform->blueMultiplier = ((((int32_t)(self->_color) & 0xff)) * 0.00392);
	Transform_set_colorTransform(DisplayObject_get_transform((DisplayObject *)self->_flashBitmap), colorTransform);
}

/**
 * Whether the camera display is smooth and filtered, or chunky and pixelated.
 * Default behavior is chunky-style.
 */
bool FlxCamera_get_antialiasing(FlxCamera *self)
{
	AS3_SELF(self);
	return AS3_NN(Bitmap *, self->_flashBitmap)->smoothing;
	return false;
}

/**
 * @private
 */
void FlxCamera_set_antialiasing(FlxCamera *self, bool Antialiasing)
{
	AS3_SELF(self);
	AS3_NN(Bitmap *, self->_flashBitmap)->smoothing = Antialiasing;
}

/**
 * The scale of the camera object, irrespective of zoom.
 * Currently yields weird display results,
 * since cameras aren't nested in an extra display object yet.
 */
FlxPoint *FlxCamera_getScale(FlxCamera *self)
{
	AS3_SELF(self);
	return FlxPoint_make((FlxPoint *)self->_point, AS3_NN(Sprite *, self->_flashSprite)->scaleX, AS3_NN(Sprite *, self->_flashSprite)->scaleY);
	return NULL;
}

/**
 * @private
 */
void FlxCamera_setScale(FlxCamera *self, Number X, Number Y)
{
	AS3_SELF(self);
	AS3_NN(Sprite *, self->_flashSprite)->scaleX = X;
	AS3_NN(Sprite *, self->_flashSprite)->scaleY = Y;
}

/**
 * Fetches a reference to the Flash <code>Sprite</code> object
 * that contains the camera display in the Flash display list.
 * Uses include 3D projection, advanced display list modification, and more.
 * NOTE: We don't recommend modifying this directly unless you are
 * fairly experienced.  For simple changes to the camera display,
 * like scaling, rotation, and color tinting, we recommend
 * using the existing <code>FlxCamera</code> variables.
 *
 * @return	A Flash <code>Sprite</code> object containing the camera display.
 */
Sprite *FlxCamera_getContainerSprite(FlxCamera *self)
{
	AS3_SELF(self);
	return self->_flashSprite;
	return NULL;
}

/**
 * Fill the camera with the specified color.
 *
 * @param	Color		The color to fill with in 0xAARRGGBB hex format.
 * @param	BlendAlpha	Whether to blend the alpha value or just wipe the previous contents.  Default is true.
 */
void FlxCamera_fill(FlxCamera *self, uint32_t Color, bool BlendAlpha)
{
	AS3_SELF(self);
	BitmapData_fillRect((BitmapData *)self->_fill, (*self->_flashRect), Color);
	BitmapData_copyPixels((BitmapData *)self->buffer, (const BitmapData *)self->_fill, (*self->_flashRect), (*self->_flashPoint), BlendAlpha);
}

/**
 * Internal helper function, handles the actual drawing of all the special effects.
 */
void FlxCamera_drawFX(FlxCamera *self)
{
	Number alphaComponent = NAN;
	AS3_SELF(self);
	/* Draw the "flash" special effect onto the buffer */
	if (self->_fxFlashAlpha > 0.0) {
		alphaComponent = AS3_SAR((int32_t)(self->_fxFlashColor), 24);
		FlxCamera_fill((FlxCamera *)self, (uint32_t)(((int64_t)(((int32_t)((uint32_t)(int32_t)(AS3_UINT((((((alphaComponent <= 0)) ? 0xff : alphaComponent)) * self->_fxFlashAlpha))) << (24 & 31)))) + (((int32_t)(self->_fxFlashColor) & 0x00ffffff)))), true);
	}
	/* Draw the "fade" special effect onto the buffer */
	if (self->_fxFadeAlpha > 0.0) {
		alphaComponent = AS3_SAR((int32_t)(self->_fxFadeColor), 24);
		FlxCamera_fill((FlxCamera *)self, (uint32_t)(((int64_t)(((int32_t)((uint32_t)(int32_t)(AS3_UINT((((((alphaComponent <= 0)) ? 0xff : alphaComponent)) * self->_fxFadeAlpha))) << (24 & 31)))) + (((int32_t)(self->_fxFadeColor) & 0x00ffffff)))), true);
	}
	if (((AS3_NN(FlxPoint *, self->_fxShakeOffset)->x != 0)) || ((AS3_NN(FlxPoint *, self->_fxShakeOffset)->y != 0))) {
		AS3_NN(Sprite *, self->_flashSprite)->x = ((self->x + self->_flashOffsetX) + AS3_NN(FlxPoint *, self->_fxShakeOffset)->x);
		AS3_NN(Sprite *, self->_flashSprite)->y = ((self->y + self->_flashOffsetY) + AS3_NN(FlxPoint *, self->_fxShakeOffset)->y);
	}
}

void FlxCamera_static_init(void)
{
}
