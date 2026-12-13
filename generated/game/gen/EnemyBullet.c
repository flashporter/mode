/* EnemyBullet.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char EnemyBullet_ImgBullet[] = "data/bot_bullet.png";
const char EnemyBullet_SndHit[] = "data/jump.mp3";
const char EnemyBullet_SndShoot[] = "data/enemy.mp3";
static const GameVT EnemyBullet_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)EnemyBullet_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)EnemyBullet_kill,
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
static const As3GcRef EnemyBullet_gcRefs[] = {
	{(uint16_t)offsetof(EnemyBullet, cameras), 0},
	{(uint16_t)offsetof(EnemyBullet, velocity), 0},
	{(uint16_t)offsetof(EnemyBullet, acceleration), 0},
	{(uint16_t)offsetof(EnemyBullet, drag), 0},
	{(uint16_t)offsetof(EnemyBullet, maxVelocity), 0},
	{(uint16_t)offsetof(EnemyBullet, scrollFactor), 0},
	{(uint16_t)offsetof(EnemyBullet, _point), 0},
	{(uint16_t)offsetof(EnemyBullet, _rect), 0},
	{(uint16_t)offsetof(EnemyBullet, last), 0},
	{(uint16_t)offsetof(EnemyBullet, path), 0},
	{(uint16_t)offsetof(EnemyBullet, origin), 0},
	{(uint16_t)offsetof(EnemyBullet, offset), 0},
	{(uint16_t)offsetof(EnemyBullet, scale), 0},
	{(uint16_t)offsetof(EnemyBullet, blend), 0},
	{(uint16_t)offsetof(EnemyBullet, framePixels), 0},
	{(uint16_t)offsetof(EnemyBullet, _animations), 0},
	{(uint16_t)offsetof(EnemyBullet, _curAnim), 0},
	{(uint16_t)offsetof(EnemyBullet, _callback), 1},
	{(uint16_t)offsetof(EnemyBullet, _pixels), 0},
	{(uint16_t)offsetof(EnemyBullet, _flashPoint), 0},
	{(uint16_t)offsetof(EnemyBullet, _flashRect), 0},
	{(uint16_t)offsetof(EnemyBullet, _flashRect2), 0},
	{(uint16_t)offsetof(EnemyBullet, _flashPointZero), 0},
	{(uint16_t)offsetof(EnemyBullet, _colorTransform), 0},
	{(uint16_t)offsetof(EnemyBullet, _matrix), 0},
};
const As3Class EnemyBullet_class = {
	"EnemyBullet", &FlxSprite_class, (void *(*)(void))EnemyBullet_new,
	.gvt = &EnemyBullet_gvt,
	.gcRefs = EnemyBullet_gcRefs,
	.gcRefCount = 25,
};

EnemyBullet *EnemyBullet_new(void)
{
	if (!EnemyBullet_inited)
		EnemyBullet_static_init();
	EnemyBullet *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &EnemyBullet_class;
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
	self->speed = NAN;
	EnemyBullet_ctor(self);
	return self;
}

void EnemyBullet_ctor(EnemyBullet *self)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, 0, 0, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, EnemyBullet_ImgBullet, true, false, 0, 0, false);
	FlxSprite_addAnimation((FlxSprite *)self, "idle", LIST(any_num(0), any_num(1)), 50, true);
	FlxSprite_addAnimation((FlxSprite *)self, "poof", LIST(any_num(2), any_num(3), any_num(4)), 50, false);
	self->speed = 120;
}

void EnemyBullet_update(EnemyBullet *self)
{
	AS3_SELF(self);
	if (!self->alive) {
		if (self->finished) {
			self->exists = false;
		}
	} else if (self->touching != 0) {
		V_FlxBasic_kill(self);
	}
}

void EnemyBullet_kill(EnemyBullet *self)
{
	AS3_SELF(self);
	if (!self->alive) {
		return;
	}
	AS3_NN(FlxPoint *, self->velocity)->x = 0;
	AS3_NN(FlxPoint *, self->velocity)->y = 0;
	if (V_FlxObject_onScreen(self, NULL)) {
		FlxG_play(EnemyBullet_SndHit, 1.0, false, true);
	}
	self->alive = false;
	FlxObject_set_solid((FlxObject *)self, false);
	FlxSprite_play((FlxSprite *)self, "poof", false);
}

void EnemyBullet_shoot(EnemyBullet *self, FlxPoint *Location, Number Angle)
{
	AS3_SELF(self);
	FlxG_play(EnemyBullet_SndShoot, 0.5, false, true);
	SUPER(FlxObject_reset((FlxObject *)self, (AS3_NN(FlxPoint *, Location)->x - ((Number)self->width / 2)), (AS3_NN(FlxPoint *, Location)->y - ((Number)self->height / 2))));
	FlxU_rotatePoint(0, self->speed, 0, 0, Angle, self->_point);
	AS3_NN(FlxPoint *, self->velocity)->x = AS3_NN(FlxPoint *, self->_point)->x;
	AS3_NN(FlxPoint *, self->velocity)->y = AS3_NN(FlxPoint *, self->_point)->y;
	FlxObject_set_solid((FlxObject *)self, true);
	FlxSprite_play((FlxSprite *)self, "idle", false);
}

bool EnemyBullet_inited;
void EnemyBullet_static_init(void)
{
	if (EnemyBullet_inited)
		return;
	EnemyBullet_inited = true;
	FlxSprite_static_init();
}
