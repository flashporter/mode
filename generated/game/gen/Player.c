/* Player.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Player_ImgSpaceman[] = "data/spaceman.png";
const char Player_SndJump[] = "data/jump.mp3";
const char Player_SndLand[] = "data/land.mp3";
const char Player_SndExplode[] = "data/asplode.mp3";
const char Player_SndExplode2[] = "data/menu_hit_2.mp3";
const char Player_SndHurt[] = "data/hurt.mp3";
const char Player_SndJam[] = "data/jam.mp3";
static const GameVT Player_gvt = {
	.FlxBasic_destroy = (void *)Player_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Player_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)Player_kill,
	.FlxSprite_resetHelpers = (void *)FlxSprite_resetHelpers,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxObject_hurt = (void *)Player_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef Player_gcRefs[] = {
	{(uint16_t)offsetof(Player, cameras), 0},
	{(uint16_t)offsetof(Player, velocity), 0},
	{(uint16_t)offsetof(Player, acceleration), 0},
	{(uint16_t)offsetof(Player, drag), 0},
	{(uint16_t)offsetof(Player, maxVelocity), 0},
	{(uint16_t)offsetof(Player, scrollFactor), 0},
	{(uint16_t)offsetof(Player, _point), 0},
	{(uint16_t)offsetof(Player, _rect), 0},
	{(uint16_t)offsetof(Player, last), 0},
	{(uint16_t)offsetof(Player, path), 0},
	{(uint16_t)offsetof(Player, origin), 0},
	{(uint16_t)offsetof(Player, offset), 0},
	{(uint16_t)offsetof(Player, scale), 0},
	{(uint16_t)offsetof(Player, blend), 0},
	{(uint16_t)offsetof(Player, framePixels), 0},
	{(uint16_t)offsetof(Player, _animations), 0},
	{(uint16_t)offsetof(Player, _curAnim), 0},
	{(uint16_t)offsetof(Player, _callback), 1},
	{(uint16_t)offsetof(Player, _pixels), 0},
	{(uint16_t)offsetof(Player, _flashPoint), 0},
	{(uint16_t)offsetof(Player, _flashRect), 0},
	{(uint16_t)offsetof(Player, _flashRect2), 0},
	{(uint16_t)offsetof(Player, _flashPointZero), 0},
	{(uint16_t)offsetof(Player, _colorTransform), 0},
	{(uint16_t)offsetof(Player, _matrix), 0},
	{(uint16_t)offsetof(Player, _bullets), 0},
	{(uint16_t)offsetof(Player, _gibs), 0},
};
const As3Class Player_class = {
	"Player", &FlxSprite_class, NULL,
	.gvt = &Player_gvt,
	.gcRefs = Player_gcRefs,
	.gcRefCount = 27,
};

Player *Player_new(int32_t X, int32_t Y, FlxGroup *Bullets, FlxEmitter *Gibs)
{
	if (!Player_inited)
		Player_static_init();
	Player *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Player_class;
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
	self->_restart = NAN;
	Player_ctor(self, X, Y, Bullets, Gibs);
	return self;
}

/* This is the player object class.  Most of the comments I would put in here */
/* would be near duplicates of the Enemy class, so if you're confused at all */
/* I'd recommend checking that out for some ideas! */
void Player_ctor(Player *self, int32_t X, int32_t Y, FlxGroup *Bullets, FlxEmitter *Gibs)
{
	uint32_t runSpeed = 0;
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, Player_ImgSpaceman, true, true, 8, 0, false);
	self->_restart = 0;
	/* bounding box tweaks */
	self->width = 6;
	self->height = 7;
	AS3_NN(FlxPoint *, self->offset)->x = 1;
	AS3_NN(FlxPoint *, self->offset)->y = 1;
	/* basic player physics */
	runSpeed = 80;
	AS3_NN(FlxPoint *, self->drag)->x = ((Number)runSpeed * 8);
	AS3_NN(FlxPoint *, self->acceleration)->y = 420;
	self->_jumpPower = 200;
	AS3_NN(FlxPoint *, self->maxVelocity)->x = (Number)(runSpeed);
	AS3_NN(FlxPoint *, self->maxVelocity)->y = self->_jumpPower;
	/* animations */
	FlxSprite_addAnimation((FlxSprite *)self, "idle", LIST(any_num(0)), 0, true);
	FlxSprite_addAnimation((FlxSprite *)self, "run", LIST(any_num(1), any_num(2), any_num(3), any_num(0)), 12, true);
	FlxSprite_addAnimation((FlxSprite *)self, "jump", LIST(any_num(4)), 0, true);
	FlxSprite_addAnimation((FlxSprite *)self, "idle_up", LIST(any_num(5)), 0, true);
	FlxSprite_addAnimation((FlxSprite *)self, "run_up", LIST(any_num(6), any_num(7), any_num(8), any_num(5)), 12, true);
	FlxSprite_addAnimation((FlxSprite *)self, "jump_up", LIST(any_num(9)), 0, true);
	FlxSprite_addAnimation((FlxSprite *)self, "jump_down", LIST(any_num(10)), 0, true);
	/* bullet stuff */
	AS3_STORE_FIELD(FlxGroup *, self, self->_bullets, Bullets);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_gibs, Gibs);
}

void Player_destroy(Player *self)
{
	AS3_SELF(self);
	SUPER(FlxSprite_destroy((FlxSprite *)self));
	AS3_STORE_FIELD(FlxGroup *, self, self->_bullets, NULL);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_gibs, NULL);
}

void Player_update(Player *self)
{
	AS3_SELF(self);
	/* game restart timer */
	if (!self->alive) {
		self->_restart += FlxG_elapsed;
		if (self->_restart > 2) {
			FlxG_resetState();
		}
		return;
	}
	/* make a little noise if you just touched the floor */
	if (FlxObject_justTouched((FlxObject *)self, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_FLOOR))) && ((AS3_NN(FlxPoint *, self->velocity)->y > 50))) {
		FlxG_play(Player_SndLand, 1.0, false, true);
	}
	/* MOVEMENT */
	AS3_NN(FlxPoint *, self->acceleration)->x = 0;
	if (AS3_NN(Keyboard *, FlxG_keys)->LEFT) {
		FlxSprite_set_facing((FlxSprite *)self, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT)));
		AS3_NN(FlxPoint *, self->acceleration)->x -= AS3_NN(FlxPoint *, self->drag)->x;
	} else if (AS3_NN(Keyboard *, FlxG_keys)->RIGHT) {
		FlxSprite_set_facing((FlxSprite *)self, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)));
		AS3_NN(FlxPoint *, self->acceleration)->x += AS3_NN(FlxPoint *, self->drag)->x;
	}
	if (Input_justPressed((Input *)FlxG_keys, "X") && !(as3_truthy(AS3_NN(FlxPoint *, self->velocity)->y))) {
		AS3_NN(FlxPoint *, self->velocity)->y = (-(Number)self->_jumpPower);
		FlxG_play(Player_SndJump, 1.0, false, true);
	}
	/* AIMING */
	if (AS3_NN(Keyboard *, FlxG_keys)->UP) {
		self->_aim = (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_UP));
	} else if (AS3_NN(Keyboard *, FlxG_keys)->DOWN && as3_truthy(AS3_NN(FlxPoint *, self->velocity)->y)) {
		self->_aim = (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_DOWN));
	} else {
		self->_aim = FlxSprite_get_facing((FlxSprite *)self);
	}
	/* ANIMATION */
	if (AS3_NN(FlxPoint *, self->velocity)->y != 0) {
		if (self->_aim == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_UP))) {
			FlxSprite_play((FlxSprite *)self, "jump_up", false);
		} else if (self->_aim == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_DOWN))) {
			FlxSprite_play((FlxSprite *)self, "jump_down", false);
		} else {
			FlxSprite_play((FlxSprite *)self, "jump", false);
		}
	} else if (AS3_NN(FlxPoint *, self->velocity)->x == 0) {
		if (self->_aim == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_UP))) {
			FlxSprite_play((FlxSprite *)self, "idle_up", false);
		} else {
			FlxSprite_play((FlxSprite *)self, "idle", false);
		}
	} else {
		if (self->_aim == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_UP))) {
			FlxSprite_play((FlxSprite *)self, "run_up", false);
		} else {
			FlxSprite_play((FlxSprite *)self, "run", false);
		}
	}
	/* SHOOTING */
	if (Input_justPressed((Input *)FlxG_keys, "C")) {
		if (FlxObject_get_flickering((FlxObject *)self)) {
			FlxG_play(Player_SndJam, 1.0, false, true);
		} else {
			FlxObject_getMidpoint((FlxObject *)self, self->_point);
			Bullet_shoot((Bullet *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)self->_bullets, &Bullet_class), Bullet)), self->_point, self->_aim);
			if (self->_aim == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_DOWN))) {
				AS3_NN(FlxPoint *, self->velocity)->y -= 36;
			}
		}
	}
}

void Player_hurt(Player *self, Number Damage)
{
	AS3_SELF(self);
	Damage = 0;
	if (FlxObject_get_flickering((FlxObject *)self)) {
		return;
	}
	FlxG_play(Player_SndHurt, 1.0, false, true);
	FlxObject_flicker((FlxObject *)self, 1.3);
	if (FlxG_score > 1000) {
		FlxG_score -= 1000;
	}
	if (AS3_NN(FlxPoint *, self->velocity)->x > 0) {
		AS3_NN(FlxPoint *, self->velocity)->x = (-(AS3_NN(FlxPoint *, self->maxVelocity)->x));
	} else {
		AS3_NN(FlxPoint *, self->velocity)->x = AS3_NN(FlxPoint *, self->maxVelocity)->x;
	}
	SUPER(FlxObject_hurt((FlxObject *)self, Damage));
}

void Player_kill(Player *self)
{
	AS3_SELF(self);
	if (!self->alive) {
		return;
	}
	FlxObject_set_solid((FlxObject *)self, false);
	FlxG_play(Player_SndExplode, 1.0, false, true);
	FlxG_play(Player_SndExplode2, 1.0, false, true);
	SUPER(FlxBasic_kill((FlxBasic *)self));
	FlxObject_flicker((FlxObject *)self, 0);
	self->exists = true;
	self->visible = false;
	FlxPoint_make((FlxPoint *)self->velocity, 0, 0);
	FlxPoint_make((FlxPoint *)self->acceleration, 0, 0);
	FlxCamera_shake((FlxCamera *)FlxG_camera, 0.005, 0.35, any_obj(NULL), true, FlxCamera_SHAKE_BOTH_AXES);
	FlxCamera_flash((FlxCamera *)FlxG_camera, 0xffd8eba2u, 0.35, any_obj(NULL), false);
	if (self->_gibs != NULL) {
		FlxEmitter_at((FlxEmitter *)self->_gibs, (FlxObject *)self);
		FlxEmitter_start((FlxEmitter *)self->_gibs, true, 5, 0, 50);
	}
}

bool Player_inited;
void Player_static_init(void)
{
	if (Player_inited)
		return;
	Player_inited = true;
	FlxSprite_static_init();
}
