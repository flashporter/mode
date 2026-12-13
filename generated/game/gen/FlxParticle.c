/* org/flixel/FlxParticle.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxParticle_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxParticle_update,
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
static const As3GcRef FlxParticle_gcRefs[] = {
	{(uint16_t)offsetof(FlxParticle, cameras), 0},
	{(uint16_t)offsetof(FlxParticle, velocity), 0},
	{(uint16_t)offsetof(FlxParticle, acceleration), 0},
	{(uint16_t)offsetof(FlxParticle, drag), 0},
	{(uint16_t)offsetof(FlxParticle, maxVelocity), 0},
	{(uint16_t)offsetof(FlxParticle, scrollFactor), 0},
	{(uint16_t)offsetof(FlxParticle, _point), 0},
	{(uint16_t)offsetof(FlxParticle, _rect), 0},
	{(uint16_t)offsetof(FlxParticle, last), 0},
	{(uint16_t)offsetof(FlxParticle, path), 0},
	{(uint16_t)offsetof(FlxParticle, origin), 0},
	{(uint16_t)offsetof(FlxParticle, offset), 0},
	{(uint16_t)offsetof(FlxParticle, scale), 0},
	{(uint16_t)offsetof(FlxParticle, blend), 0},
	{(uint16_t)offsetof(FlxParticle, framePixels), 0},
	{(uint16_t)offsetof(FlxParticle, _animations), 0},
	{(uint16_t)offsetof(FlxParticle, _curAnim), 0},
	{(uint16_t)offsetof(FlxParticle, _callback), 1},
	{(uint16_t)offsetof(FlxParticle, _pixels), 0},
	{(uint16_t)offsetof(FlxParticle, _flashPoint), 0},
	{(uint16_t)offsetof(FlxParticle, _flashRect), 0},
	{(uint16_t)offsetof(FlxParticle, _flashRect2), 0},
	{(uint16_t)offsetof(FlxParticle, _flashPointZero), 0},
	{(uint16_t)offsetof(FlxParticle, _colorTransform), 0},
	{(uint16_t)offsetof(FlxParticle, _matrix), 0},
};
const As3Class FlxParticle_class = {
	"FlxParticle", &FlxSprite_class, (void *(*)(void))FlxParticle_new,
	.gvt = &FlxParticle_gvt,
	.gcRefs = FlxParticle_gcRefs,
	.gcRefCount = 25,
};

FlxParticle *FlxParticle_new(void)
{
	if (!FlxParticle_inited)
		FlxParticle_static_init();
	FlxParticle *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxParticle_class;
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
	self->lifespan = NAN;
	self->friction = NAN;
	FlxParticle_ctor(self);
	return self;
}

/**
 * Instantiate a new particle.  Like <code>FlxSprite</code>, all meaningful creation
 * happens during <code>loadGraphic()</code> or <code>makeGraphic()</code> or whatever.
 */
void FlxParticle_ctor(FlxParticle *self)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, 0, 0, NULL));
	self->lifespan = 0;
	self->friction = 500;
}

/**
 * The particle's main update logic.  Basically it checks to see if it should
 * be dead yet, and then has some special bounce behavior if there is some gravity on it.
 */
void FlxParticle_update(FlxParticle *self)
{
	AS3_SELF(self);
	/* lifespan behavior */
	if (self->lifespan <= 0) {
		return;
	}
	self->lifespan -= FlxG_elapsed;
	if (self->lifespan <= 0) {
		V_FlxBasic_kill(self);
	}
	/* simpler bounce/spin behavior for now */
	if (self->touching != 0) {
		if (self->angularVelocity != 0) {
			self->angularVelocity = (-self->angularVelocity);
		}
	}
	if (AS3_NN(FlxPoint *, self->acceleration)->y > 0) {
		/* special behavior for particles with gravity */
		if (((int32_t)(self->touching) & (int32_t)((*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_FLOOR)))) != 0) {
			AS3_NN(FlxPoint *, self->drag)->x = self->friction;
			if (!((((int32_t)(self->wasTouching) & (int32_t)((*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_FLOOR))))) != 0)) {
				if (AS3_NN(FlxPoint *, self->velocity)->y < ((-self->elasticity) * 10)) {
					if (self->angularVelocity != 0) {
						self->angularVelocity *= (-self->elasticity);
					}
				} else {
					AS3_NN(FlxPoint *, self->velocity)->y = 0;
					self->angularVelocity = 0;
				}
			}
		} else {
			AS3_NN(FlxPoint *, self->drag)->x = 0;
		}
	}
}

/**
 * Triggered whenever this object is launched by a <code>FlxEmitter</code>.
 * You can override this to add custom behavior like a sound or AI or something.
 */
void FlxParticle_onEmit(FlxParticle *self)
{
	AS3_SELF(self);
}

bool FlxParticle_inited;
void FlxParticle_static_init(void)
{
	if (FlxParticle_inited)
		return;
	FlxParticle_inited = true;
	FlxSprite_static_init();
}
