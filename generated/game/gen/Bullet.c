/* Bullet.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Bullet_ImgBullet[] = "data/bullet.png";
const char Bullet_SndHit[] = "data/jump.mp3";
const char Bullet_SndShoot[] = "data/shoot.mp3";
static const GameVT Bullet_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Bullet_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)Bullet_kill,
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
static const As3GcRef Bullet_gcRefs[] = {
	{(uint16_t)offsetof(Bullet, cameras), 0},
	{(uint16_t)offsetof(Bullet, velocity), 0},
	{(uint16_t)offsetof(Bullet, acceleration), 0},
	{(uint16_t)offsetof(Bullet, drag), 0},
	{(uint16_t)offsetof(Bullet, maxVelocity), 0},
	{(uint16_t)offsetof(Bullet, scrollFactor), 0},
	{(uint16_t)offsetof(Bullet, _point), 0},
	{(uint16_t)offsetof(Bullet, _rect), 0},
	{(uint16_t)offsetof(Bullet, last), 0},
	{(uint16_t)offsetof(Bullet, path), 0},
	{(uint16_t)offsetof(Bullet, origin), 0},
	{(uint16_t)offsetof(Bullet, offset), 0},
	{(uint16_t)offsetof(Bullet, scale), 0},
	{(uint16_t)offsetof(Bullet, blend), 0},
	{(uint16_t)offsetof(Bullet, framePixels), 0},
	{(uint16_t)offsetof(Bullet, _animations), 0},
	{(uint16_t)offsetof(Bullet, _curAnim), 0},
	{(uint16_t)offsetof(Bullet, _callback), 1},
	{(uint16_t)offsetof(Bullet, _pixels), 0},
	{(uint16_t)offsetof(Bullet, _flashPoint), 0},
	{(uint16_t)offsetof(Bullet, _flashRect), 0},
	{(uint16_t)offsetof(Bullet, _flashRect2), 0},
	{(uint16_t)offsetof(Bullet, _flashPointZero), 0},
	{(uint16_t)offsetof(Bullet, _colorTransform), 0},
	{(uint16_t)offsetof(Bullet, _matrix), 0},
};
const As3Class Bullet_class = {
	"Bullet", &FlxSprite_class, (void *(*)(void))Bullet_new,
	.gvt = &Bullet_gvt,
	.gcRefs = Bullet_gcRefs,
	.gcRefCount = 25,
};

Bullet *Bullet_new(void)
{
	if (!Bullet_inited)
		Bullet_static_init();
	Bullet *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Bullet_class;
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
	Bullet_ctor(self);
	return self;
}

void Bullet_ctor(Bullet *self)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, 0, 0, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, Bullet_ImgBullet, true, false, 0, 0, false);
	self->width = 6;
	self->height = 6;
	AS3_NN(FlxPoint *, self->offset)->x = 1;
	AS3_NN(FlxPoint *, self->offset)->y = 1;
	FlxSprite_addAnimation((FlxSprite *)self, "up", LIST(any_num(0)), 0, true);
	FlxSprite_addAnimation((FlxSprite *)self, "down", LIST(any_num(1)), 0, true);
	FlxSprite_addAnimation((FlxSprite *)self, "left", LIST(any_num(2)), 0, true);
	FlxSprite_addAnimation((FlxSprite *)self, "right", LIST(any_num(3)), 0, true);
	FlxSprite_addAnimation((FlxSprite *)self, "poof", LIST(any_num(4), any_num(5), any_num(6), any_num(7)), 50, false);
	self->speed = 360;
}

void Bullet_update(Bullet *self)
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

void Bullet_kill(Bullet *self)
{
	AS3_SELF(self);
	if (!self->alive) {
		return;
	}
	AS3_NN(FlxPoint *, self->velocity)->x = 0;
	AS3_NN(FlxPoint *, self->velocity)->y = 0;
	if (V_FlxObject_onScreen(self, NULL)) {
		FlxG_play(Bullet_SndHit, 1.0, false, true);
	}
	self->alive = false;
	FlxObject_set_solid((FlxObject *)self, false);
	FlxSprite_play((FlxSprite *)self, "poof", false);
}

void Bullet_shoot(Bullet *self, FlxPoint *Location, uint32_t Aim)
{
	int _s1;
	uint32_t _t2;
	AS3_SELF(self);
	FlxG_play(Bullet_SndShoot, 1.0, false, true);
	SUPER(FlxObject_reset((FlxObject *)self, (AS3_NN(FlxPoint *, Location)->x - ((Number)self->width / 2)), (AS3_NN(FlxPoint *, Location)->y - ((Number)self->height / 2))));
	FlxObject_set_solid((FlxObject *)self, true);
	_t2 = Aim;
	_s1 = (_t2 == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_UP))) ? 0 : (_t2 == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_DOWN))) ? 1 : (_t2 == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))) ? 2 : (_t2 == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT))) ? 3 : 4;
	switch (_s1) {
	case 0:
		FlxSprite_play((FlxSprite *)self, "up", false);
		AS3_NN(FlxPoint *, self->velocity)->y = (-self->speed);
		break;
	case 1:
		FlxSprite_play((FlxSprite *)self, "down", false);
		AS3_NN(FlxPoint *, self->velocity)->y = self->speed;
		break;
	case 2:
		FlxSprite_play((FlxSprite *)self, "left", false);
		AS3_NN(FlxPoint *, self->velocity)->x = (-self->speed);
		break;
	case 3:
		FlxSprite_play((FlxSprite *)self, "right", false);
		AS3_NN(FlxPoint *, self->velocity)->x = self->speed;
		break;
	case 4:
		break;
		;
	}
}

bool Bullet_inited;
void Bullet_static_init(void)
{
	if (Bullet_inited)
		return;
	Bullet_inited = true;
	FlxSprite_static_init();
}
