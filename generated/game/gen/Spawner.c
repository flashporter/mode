/* Spawner.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Spawner_ImgSpawner[] = "data/spawner.png";
const char Spawner_SndExplode[] = "data/asplode.mp3";
const char Spawner_SndExplode2[] = "data/menu_hit_2.mp3";
const char Spawner_SndHit[] = "data/hit.mp3";
static const GameVT Spawner_gvt = {
	.FlxBasic_destroy = (void *)Spawner_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Spawner_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)Spawner_kill,
	.FlxSprite_resetHelpers = (void *)FlxSprite_resetHelpers,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxObject_hurt = (void *)Spawner_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef Spawner_gcRefs[] = {
	{(uint16_t)offsetof(Spawner, cameras), 0},
	{(uint16_t)offsetof(Spawner, velocity), 0},
	{(uint16_t)offsetof(Spawner, acceleration), 0},
	{(uint16_t)offsetof(Spawner, drag), 0},
	{(uint16_t)offsetof(Spawner, maxVelocity), 0},
	{(uint16_t)offsetof(Spawner, scrollFactor), 0},
	{(uint16_t)offsetof(Spawner, _point), 0},
	{(uint16_t)offsetof(Spawner, _rect), 0},
	{(uint16_t)offsetof(Spawner, last), 0},
	{(uint16_t)offsetof(Spawner, path), 0},
	{(uint16_t)offsetof(Spawner, origin), 0},
	{(uint16_t)offsetof(Spawner, offset), 0},
	{(uint16_t)offsetof(Spawner, scale), 0},
	{(uint16_t)offsetof(Spawner, blend), 0},
	{(uint16_t)offsetof(Spawner, framePixels), 0},
	{(uint16_t)offsetof(Spawner, _animations), 0},
	{(uint16_t)offsetof(Spawner, _curAnim), 0},
	{(uint16_t)offsetof(Spawner, _callback), 1},
	{(uint16_t)offsetof(Spawner, _pixels), 0},
	{(uint16_t)offsetof(Spawner, _flashPoint), 0},
	{(uint16_t)offsetof(Spawner, _flashRect), 0},
	{(uint16_t)offsetof(Spawner, _flashRect2), 0},
	{(uint16_t)offsetof(Spawner, _flashPointZero), 0},
	{(uint16_t)offsetof(Spawner, _colorTransform), 0},
	{(uint16_t)offsetof(Spawner, _matrix), 0},
	{(uint16_t)offsetof(Spawner, _bots), 0},
	{(uint16_t)offsetof(Spawner, _botBullets), 0},
	{(uint16_t)offsetof(Spawner, _botGibs), 0},
	{(uint16_t)offsetof(Spawner, _gibs), 0},
	{(uint16_t)offsetof(Spawner, _player), 0},
};
const As3Class Spawner_class = {
	"Spawner", &FlxSprite_class, NULL,
	.gvt = &Spawner_gvt,
	.gcRefs = Spawner_gcRefs,
	.gcRefCount = 30,
};

Spawner *Spawner_new(int32_t X, int32_t Y, FlxEmitter *Gibs, FlxGroup *Bots, FlxGroup *BotBullets, FlxEmitter *BotGibs, Player *ThePlayer)
{
	if (!Spawner_inited)
		Spawner_static_init();
	Spawner *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Spawner_class;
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
	self->_timer = NAN;
	Spawner_ctor(self, X, Y, Gibs, Bots, BotBullets, BotGibs, ThePlayer);
	return self;
}

void Spawner_ctor(Spawner *self, int32_t X, int32_t Y, FlxEmitter *Gibs, FlxGroup *Bots, FlxGroup *BotBullets, FlxEmitter *BotGibs, Player *ThePlayer)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, Spawner_ImgSpawner, true, false, 0, 0, false);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_gibs, Gibs);
	AS3_STORE_FIELD(FlxGroup *, self, self->_bots, Bots);
	AS3_STORE_FIELD(FlxGroup *, self, self->_botBullets, BotBullets);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_botGibs, BotGibs);
	AS3_STORE_FIELD(Player *, self, self->_player, ThePlayer);
	self->_timer = (FlxG_random() * 20);
	self->_open = false;
	self->health = 8;
	FlxSprite_addAnimation((FlxSprite *)self, "open", LIST(any_num(1), any_num(2), any_num(3), any_num(4), any_num(5)), 40, false);
	FlxSprite_addAnimation((FlxSprite *)self, "close", LIST(any_num(4), any_num(3), any_num(2), any_num(1), any_num(0)), 40, false);
	FlxSprite_addAnimation((FlxSprite *)self, "dead", LIST(any_num(6)), 0, true);
}

void Spawner_destroy(Spawner *self)
{
	AS3_SELF(self);
	SUPER(FlxSprite_destroy((FlxSprite *)self));
	AS3_STORE_FIELD(FlxGroup *, self, self->_bots, NULL);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_botGibs, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->_botBullets, NULL);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_gibs, NULL);
	AS3_STORE_FIELD(Player *, self, self->_player, NULL);
}

void Spawner_update(Spawner *self)
{
	uint32_t limit = 0;
	AS3_SELF(self);
	self->_timer += FlxG_elapsed;
	limit = 20;
	if (V_FlxObject_onScreen(self, NULL)) {
		limit = 4;
	}
	if (self->_timer > limit) {
		self->_timer = 0;
		Spawner_makeBot((Spawner *)self);
	} else if (self->_timer > (limit - 0.35)) {
		if (!self->_open) {
			self->_open = true;
			FlxSprite_play((FlxSprite *)self, "open", false);
		}
	} else if (self->_timer > 1) {
		if (self->_open) {
			FlxSprite_play((FlxSprite *)self, "close", false);
			self->_open = false;
		}
	}
	SUPER(FlxBasic_update((FlxBasic *)self));
}

void Spawner_hurt(Spawner *self, Number Damage)
{
	AS3_SELF(self);
	FlxG_play(Spawner_SndHit, 1.0, false, true);
	FlxObject_flicker((FlxObject *)self, 0.2);
	FlxG_score += 50;
	SUPER(FlxObject_hurt((FlxObject *)self, Damage));
}

void Spawner_kill(Spawner *self)
{
	AS3_SELF(self);
	if (!self->alive) {
		return;
	}
	FlxG_play(Spawner_SndExplode, 1.0, false, true);
	FlxG_play(Spawner_SndExplode2, 1.0, false, true);
	SUPER(FlxBasic_kill((FlxBasic *)self));
	self->active = false;
	self->exists = true;
	FlxObject_set_solid((FlxObject *)self, false);
	FlxObject_flicker((FlxObject *)self, 0);
	FlxSprite_play((FlxSprite *)self, "dead", false);
	FlxCamera_shake((FlxCamera *)FlxG_camera, 0.007, 0.25, any_obj(NULL), true, FlxCamera_SHAKE_BOTH_AXES);
	FlxCamera_flash((FlxCamera *)FlxG_camera, 0xffd8eba2u, 0.65, any_fn(self, (void *)Spawner_turnOffSlowMo), false);
	FlxG_timeScale = 0.35;
	Spawner_makeBot((Spawner *)self);
	FlxEmitter_at((FlxEmitter *)self->_gibs, (FlxObject *)self);
	FlxEmitter_start((FlxEmitter *)self->_gibs, true, 3, 0.1, 0);
	FlxG_score += 1000;
}

void Spawner_makeBot(Spawner *self)
{
	AS3_SELF(self);
	Enemy_init((Enemy *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)self->_bots, &Enemy_class), Enemy)), AS3_INT((self->x + ((Number)self->width / 2))), AS3_INT((self->y + ((Number)self->height / 2))), self->_botBullets, self->_botGibs, self->_player);
}

void Spawner_turnOffSlowMo(Spawner *self)
{
	AS3_SELF(self);
	FlxG_timeScale = 1.0;
}

bool Spawner_inited;
void Spawner_static_init(void)
{
	if (Spawner_inited)
		return;
	Spawner_inited = true;
	FlxSprite_static_init();
}
