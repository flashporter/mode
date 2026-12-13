/* org/flixel/FlxButton.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char FlxButton_ImgDefaultButton[] = "org/flixel/data/button.png";
const char FlxButton_SndBeep[] = "org/flixel/data/beep.mp3";
uint32_t FlxButton_NORMAL = 0;
uint32_t FlxButton_HIGHLIGHT = 1;
uint32_t FlxButton_PRESSED = 2;

static const GameVT FlxButton_gvt = {
	.FlxBasic_destroy = (void *)FlxButton_destroy,
	.FlxBasic_preUpdate = (void *)FlxButton_preUpdate,
	.FlxBasic_update = (void *)FlxButton_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxButton_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxSprite_resetHelpers = (void *)FlxButton_resetHelpers,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxObject_hurt = (void *)FlxObject_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef FlxButton_gcRefs[] = {
	{(uint16_t)offsetof(FlxButton, cameras), 0},
	{(uint16_t)offsetof(FlxButton, velocity), 0},
	{(uint16_t)offsetof(FlxButton, acceleration), 0},
	{(uint16_t)offsetof(FlxButton, drag), 0},
	{(uint16_t)offsetof(FlxButton, maxVelocity), 0},
	{(uint16_t)offsetof(FlxButton, scrollFactor), 0},
	{(uint16_t)offsetof(FlxButton, _point), 0},
	{(uint16_t)offsetof(FlxButton, _rect), 0},
	{(uint16_t)offsetof(FlxButton, last), 0},
	{(uint16_t)offsetof(FlxButton, path), 0},
	{(uint16_t)offsetof(FlxButton, origin), 0},
	{(uint16_t)offsetof(FlxButton, offset), 0},
	{(uint16_t)offsetof(FlxButton, scale), 0},
	{(uint16_t)offsetof(FlxButton, blend), 0},
	{(uint16_t)offsetof(FlxButton, framePixels), 0},
	{(uint16_t)offsetof(FlxButton, _animations), 0},
	{(uint16_t)offsetof(FlxButton, _curAnim), 0},
	{(uint16_t)offsetof(FlxButton, _callback), 1},
	{(uint16_t)offsetof(FlxButton, _pixels), 0},
	{(uint16_t)offsetof(FlxButton, _flashPoint), 0},
	{(uint16_t)offsetof(FlxButton, _flashRect), 0},
	{(uint16_t)offsetof(FlxButton, _flashRect2), 0},
	{(uint16_t)offsetof(FlxButton, _flashPointZero), 0},
	{(uint16_t)offsetof(FlxButton, _colorTransform), 0},
	{(uint16_t)offsetof(FlxButton, _matrix), 0},
	{(uint16_t)offsetof(FlxButton, label), 0},
	{(uint16_t)offsetof(FlxButton, labelOffset), 0},
	{(uint16_t)offsetof(FlxButton, onUp), 1},
	{(uint16_t)offsetof(FlxButton, onDown), 1},
	{(uint16_t)offsetof(FlxButton, onOver), 1},
	{(uint16_t)offsetof(FlxButton, onOut), 1},
	{(uint16_t)offsetof(FlxButton, soundOver), 0},
	{(uint16_t)offsetof(FlxButton, soundOut), 0},
	{(uint16_t)offsetof(FlxButton, soundDown), 0},
	{(uint16_t)offsetof(FlxButton, soundUp), 0},
};
const As3Class FlxButton_class = {
	"FlxButton", &FlxSprite_class, NULL,
	.gvt = &FlxButton_gvt,
	.gcRefs = FlxButton_gcRefs,
	.gcRefCount = 35,
};

FlxButton *FlxButton_new(Number X, Number Y, const char *Label, Any OnClick)
{
	if (!FlxButton_inited)
		FlxButton_static_init();
	FlxButton *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxButton_class;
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
	AS3_STORE_WB_ANY(self->onUp, ANY_NULL);
	AS3_STORE_WB_ANY(self->onDown, ANY_NULL);
	AS3_STORE_WB_ANY(self->onOver, ANY_NULL);
	AS3_STORE_WB_ANY(self->onOut, ANY_NULL);
	FlxButton_ctor(self, X, Y, Label, OnClick);
	return self;
}

/**
 * Creates a new <code>FlxButton</code> object with a gray background
 * and a callback function on the UI thread.
 *
 * @param	X			The X position of the button.
 * @param	Y			The Y position of the button.
 * @param	Label		The text that you want to appear on the button.
 * @param	OnClick		The function to call whenever the button is clicked.
 */
void FlxButton_ctor(FlxButton *self, Number X, Number Y, const char *Label, Any OnClick)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	if (Label != NULL) {
		AS3_STORE_FIELD(FlxText *, self, self->label, FlxText_new(0, 0, 80, Label, true));
		FlxText_setFormat((FlxText *)self->label, NULL, 8, AS3_UINT(0x333333), "center", 0);
		AS3_STORE_FIELD(FlxPoint *, self, self->labelOffset, FlxPoint_new((-1), 3));
	}
	FlxSprite_loadGraphic((FlxSprite *)self, FlxButton_ImgDefaultButton, true, false, 80, 20, false);
	AS3_STORE_WB_ANY(self->onUp, OnClick);
	AS3_STORE_WB_ANY(self->onDown, any_obj(NULL));
	AS3_STORE_WB_ANY(self->onOut, any_obj(NULL));
	AS3_STORE_WB_ANY(self->onOver, any_obj(NULL));
	AS3_STORE_FIELD(FlxSound *, self, self->soundOver, NULL);
	AS3_STORE_FIELD(FlxSound *, self, self->soundOut, NULL);
	AS3_STORE_FIELD(FlxSound *, self, self->soundDown, NULL);
	AS3_STORE_FIELD(FlxSound *, self, self->soundUp, NULL);
	self->status = FlxButton_NORMAL;
	self->_onToggle = false;
	self->_pressed = false;
	self->_initialized = false;
}

/**
 * Called by the game state when state is changed (if this object belongs to the state)
 */
void FlxButton_destroy(FlxButton *self)
{
	AS3_SELF(self);
	if (FlxG_get_stage() != NULL) {
		V_EventDispatcher_removeEventListener(FlxG_get_stage(), MouseEvent_MOUSE_UP, any_fn(self, (void *)FlxButton_onMouseUp), false);
	}
	if (self->label != NULL) {
		V_FlxBasic_destroy(self->label);
		AS3_STORE_FIELD(FlxText *, self, self->label, NULL);
	}
	AS3_STORE_WB_ANY(self->onUp, any_obj(NULL));
	AS3_STORE_WB_ANY(self->onDown, any_obj(NULL));
	AS3_STORE_WB_ANY(self->onOut, any_obj(NULL));
	AS3_STORE_WB_ANY(self->onOver, any_obj(NULL));
	if (self->soundOver != NULL) {
		V_FlxBasic_destroy(self->soundOver);
	}
	if (self->soundOut != NULL) {
		V_FlxBasic_destroy(self->soundOut);
	}
	if (self->soundDown != NULL) {
		V_FlxBasic_destroy(self->soundDown);
	}
	if (self->soundUp != NULL) {
		V_FlxBasic_destroy(self->soundUp);
	}
	SUPER(FlxSprite_destroy((FlxSprite *)self));
}

/**
 * Since button uses its own mouse handler for thread reasons,
 * we run a little pre-check here to make sure that we only add
 * the mouse handler when it is actually safe to do so.
 */
void FlxButton_preUpdate(FlxButton *self)
{
	AS3_SELF(self);
	SUPER(FlxObject_preUpdate((FlxObject *)self));
	if (!self->_initialized) {
		if (FlxG_get_stage() != NULL) {
			V_EventDispatcher_addEventListener(FlxG_get_stage(), MouseEvent_MOUSE_UP, any_fn(self, (void *)FlxButton_onMouseUp), false, 0, false);
			self->_initialized = true;
		}
	}
}

/**
 * Called by the game loop automatically, handles mouseover and click detection.
 */
void FlxButton_update(FlxButton *self)
{
	int _s1;
	uint32_t _t2;
	AS3_SELF(self);
	FlxButton_updateButton((FlxButton *)self);
	/* Basic button logic */
	/* Default button appearance is to simply update */
	/* the label appearance based on animation frame. */
	if (self->label == NULL) {
		return;
	}
	_t2 = FlxSprite_get_frame((FlxSprite *)self);
	_s1 = (_t2 == FlxButton_HIGHLIGHT) ? 0 : (_t2 == FlxButton_PRESSED) ? 1 : (_t2 == FlxButton_NORMAL) ? 2 : 3;
	switch (_s1) {
	case 0:
		/* Extra behavior to accomodate checkbox logic. */
		FlxSprite_set_alpha((FlxSprite *)self->label, 1.0);
		break;
	case 1:
		FlxSprite_set_alpha((FlxSprite *)self->label, 0.5);
		AS3_NN(FlxText *, self->label)->y++;
		break;
	case 2:
	case 3:
		FlxSprite_set_alpha((FlxSprite *)self->label, 0.8);
		break;
		;
	}
}

/**
 * Basic button update logic
 */
void FlxButton_updateButton(FlxButton *self)
{
	FlxCamera *camera = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	bool offAll = false;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	/* Figure out if the button is highlighted or pressed or what */
	/* (ignore checkbox behavior for now). */
	if (Mouse_get_visible(FlxG_mouse)) {
		if (self->cameras == NULL) {
			AS3_STORE_FIELD(As3List *, self, self->cameras, FlxG_cameras);
		}
		i = 0;
		l = AS3_NN(As3List *, self->cameras)->length;
		offAll = true;
		while (i < l) {
			camera = AS3_AS(any_to_inst((_t1 = self->cameras, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxCamera);
			Mouse_getWorldPosition((Mouse *)FlxG_mouse, camera, self->_point);
			if (V_FlxObject_overlapsPoint(self, self->_point, true, camera)) {
				offAll = false;
				if (Mouse_justPressed((Mouse *)FlxG_mouse)) {
					self->status = FlxButton_PRESSED;
					if (!any_is_null(self->onDown)) {
						any_callv(self->onDown, 0, NULL);
					}
					if (self->soundDown != NULL) {
						FlxSound_play((FlxSound *)self->soundDown, true);
					}
				}
				if (self->status == FlxButton_NORMAL) {
					self->status = FlxButton_HIGHLIGHT;
					if (!any_is_null(self->onOver)) {
						any_callv(self->onOver, 0, NULL);
					}
					if (self->soundOver != NULL) {
						FlxSound_play((FlxSound *)self->soundOver, true);
					}
				}
			}
		}
		if (offAll) {
			if (self->status != FlxButton_NORMAL) {
				if (!any_is_null(self->onOut)) {
					any_callv(self->onOut, 0, NULL);
				}
				if (self->soundOut != NULL) {
					FlxSound_play((FlxSound *)self->soundOut, true);
				}
			}
			self->status = FlxButton_NORMAL;
		}
	}
	/* Then if the label and/or the label offset exist, */
	/* position them to match the button. */
	if (self->label != NULL) {
		AS3_NN(FlxText *, self->label)->x = self->x;
		AS3_NN(FlxText *, self->label)->y = self->y;
	}
	if (self->labelOffset != NULL) {
		AS3_NN(FlxText *, self->label)->x += AS3_NN(FlxPoint *, self->labelOffset)->x;
		AS3_NN(FlxText *, self->label)->y += AS3_NN(FlxPoint *, self->labelOffset)->y;
	}
	/* Then pick the appropriate frame of animation */
	if (((self->status == FlxButton_HIGHLIGHT)) && self->_onToggle) {
		FlxSprite_set_frame((FlxSprite *)self, FlxButton_NORMAL);
	} else {
		FlxSprite_set_frame((FlxSprite *)self, self->status);
	}
}

/**
 * Just draws the button graphic and text label to the screen.
 */
void FlxButton_draw(FlxButton *self)
{
	AS3_SELF(self);
	SUPER(FlxSprite_draw((FlxSprite *)self));
	if (self->label != NULL) {
		AS3_STORE_WB(FlxPoint *, AS3_NN(FlxText *, self->label)->scrollFactor, self->scrollFactor);
		AS3_STORE_WB(As3List *, AS3_NN(FlxText *, self->label)->cameras, self->cameras);
		V_FlxBasic_draw(self->label);
	}
}

/**
 * Updates the size of the text field to match the button.
 */
void FlxButton_resetHelpers(FlxButton *self)
{
	AS3_SELF(self);
	SUPER(FlxSprite_resetHelpers((FlxSprite *)self));
	if (self->label != NULL) {
		AS3_NN(FlxText *, self->label)->width = self->width;
	}
}

/**
 * Set sounds to play during mouse-button interactions.
 * These operations can be done manually as well, and the public
 * sound variables can be used after this for more fine-tuning,
 * such as positional audio, etc.
 *
 * @param SoundOver			What embedded sound effect to play when the mouse goes over the button. Default is null, or no sound.
 * @param SoundOverVolume	How load the that sound should be.
 * @param SoundOut			What embedded sound effect to play when the mouse leaves the button area. Default is null, or no sound.
 * @param SoundOutVolume	How load the that sound should be.
 * @param SoundDown			What embedded sound effect to play when the mouse presses the button down. Default is null, or no sound.
 * @param SoundDownVolume	How load the that sound should be.
 * @param SoundUp			What embedded sound effect to play when the mouse releases the button. Default is null, or no sound.
 * @param SoundUpVolume		How load the that sound should be.
 */
void FlxButton_setSounds(FlxButton *self, const void *SoundOver, Number SoundOverVolume, const void *SoundOut, Number SoundOutVolume, const void *SoundDown, Number SoundDownVolume, const void *SoundUp, Number SoundUpVolume)
{
	AS3_SELF(self);
	if (SoundOver != NULL) {
		AS3_STORE_FIELD(FlxSound *, self, self->soundOver, FlxG_loadSound(SoundOver, SoundOverVolume, false, false, false, NULL));
	}
	if (SoundOut != NULL) {
		AS3_STORE_FIELD(FlxSound *, self, self->soundOut, FlxG_loadSound(SoundOut, SoundOutVolume, false, false, false, NULL));
	}
	if (SoundDown != NULL) {
		AS3_STORE_FIELD(FlxSound *, self, self->soundDown, FlxG_loadSound(SoundDown, SoundDownVolume, false, false, false, NULL));
	}
	if (SoundUp != NULL) {
		AS3_STORE_FIELD(FlxSound *, self, self->soundUp, FlxG_loadSound(SoundUp, SoundUpVolume, false, false, false, NULL));
	}
}

/**
 * Use this to toggle checkbox-style behavior.
 */
bool FlxButton_get_on(FlxButton *self)
{
	AS3_SELF(self);
	return self->_onToggle;
	return false;
}

/**
 * @private
 */
void FlxButton_set_on(FlxButton *self, bool On)
{
	AS3_SELF(self);
	self->_onToggle = On;
}

/**
 * Internal function for handling the actual callback call (for UI thread dependent calls like <code>FlxU.openURL()</code>).
 */
void FlxButton_onMouseUp(FlxButton *self, MouseEvent *event)
{
	AS3_SELF(self);
	if (((!self->exists || !self->visible) || !self->active) || ((self->status != FlxButton_PRESSED))) {
		return;
	}
	if (!any_is_null(self->onUp)) {
		any_callv(self->onUp, 0, NULL);
	}
	if (self->soundUp != NULL) {
		FlxSound_play((FlxSound *)self->soundUp, true);
	}
}

bool FlxButton_inited;
void FlxButton_static_init(void)
{
	if (FlxButton_inited)
		return;
	FlxButton_inited = true;
	FlxSprite_static_init();
}
