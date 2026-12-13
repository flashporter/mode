/* Enemy.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Enemy_ImgBot[] = "data/bot.png";
const char Enemy_ImgJet[] = "data/jet.png";
const char Enemy_SndExplode[] = "data/asplode.mp3";
const char Enemy_SndHit[] = "data/hit.mp3";
const char Enemy_SndJet[] = "data/jet.mp3";
static const GameVT Enemy_gvt = {
	.FlxBasic_destroy = (void *)Enemy_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Enemy_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)Enemy_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)Enemy_kill,
	.FlxSprite_resetHelpers = (void *)FlxSprite_resetHelpers,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxObject_hurt = (void *)Enemy_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef Enemy_gcRefs[] = {
	{(uint16_t)offsetof(Enemy, cameras), 0},
	{(uint16_t)offsetof(Enemy, velocity), 0},
	{(uint16_t)offsetof(Enemy, acceleration), 0},
	{(uint16_t)offsetof(Enemy, drag), 0},
	{(uint16_t)offsetof(Enemy, maxVelocity), 0},
	{(uint16_t)offsetof(Enemy, scrollFactor), 0},
	{(uint16_t)offsetof(Enemy, _point), 0},
	{(uint16_t)offsetof(Enemy, _rect), 0},
	{(uint16_t)offsetof(Enemy, last), 0},
	{(uint16_t)offsetof(Enemy, path), 0},
	{(uint16_t)offsetof(Enemy, origin), 0},
	{(uint16_t)offsetof(Enemy, offset), 0},
	{(uint16_t)offsetof(Enemy, scale), 0},
	{(uint16_t)offsetof(Enemy, blend), 0},
	{(uint16_t)offsetof(Enemy, framePixels), 0},
	{(uint16_t)offsetof(Enemy, _animations), 0},
	{(uint16_t)offsetof(Enemy, _curAnim), 0},
	{(uint16_t)offsetof(Enemy, _callback), 1},
	{(uint16_t)offsetof(Enemy, _pixels), 0},
	{(uint16_t)offsetof(Enemy, _flashPoint), 0},
	{(uint16_t)offsetof(Enemy, _flashRect), 0},
	{(uint16_t)offsetof(Enemy, _flashRect2), 0},
	{(uint16_t)offsetof(Enemy, _flashPointZero), 0},
	{(uint16_t)offsetof(Enemy, _colorTransform), 0},
	{(uint16_t)offsetof(Enemy, _matrix), 0},
	{(uint16_t)offsetof(Enemy, _player), 0},
	{(uint16_t)offsetof(Enemy, _bullets), 0},
	{(uint16_t)offsetof(Enemy, _gibs), 0},
	{(uint16_t)offsetof(Enemy, _jets), 0},
	{(uint16_t)offsetof(Enemy, _playerMidpoint), 0},
};
const As3Class Enemy_class = {
	"Enemy", &FlxSprite_class, (void *(*)(void))Enemy_new,
	.gvt = &Enemy_gvt,
	.gcRefs = Enemy_gcRefs,
	.gcRefCount = 30,
};

Enemy *Enemy_new(void)
{
	if (!Enemy_inited)
		Enemy_static_init();
	Enemy *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Enemy_class;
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
	self->_thrust = NAN;
	self->_timer = NAN;
	self->_shotClock = NAN;
	Enemy_ctor(self);
	return self;
}

/* This is the constructor for the enemy class.  Because we are */
/* recycling enemies, we don't want our constructor to have any */
/* required parameters. */
void Enemy_ctor(Enemy *self)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, 0, 0, NULL));
	FlxSprite_loadRotatedGraphic((FlxSprite *)self, Enemy_ImgBot, 64, 0, false, true);
	/* We want the enemy's "hit box" or actual size to be */
	/* smaller than the enemy graphic itself, just by a few pixels. */
	self->width = 12;
	self->height = 12;
	FlxSprite_centerOffsets((FlxSprite *)self, false);
	/* Here we are setting up the jet particles */
	/* that shoot out the back of the ship. */
	AS3_STORE_FIELD(FlxEmitter *, self, self->_jets, FlxEmitter_new(0, 0, 0));
	FlxEmitter_setRotation((FlxEmitter *)self->_jets, 0, 0);
	FlxEmitter_makeParticles((FlxEmitter *)self->_jets, Enemy_ImgJet, 15, 0, false, 0);
	/* These parameters help control the ship's */
	/* speed and direction during the update() loop. */
	self->maxAngular = 120;
	self->angularDrag = 400;
	AS3_NN(FlxPoint *, self->drag)->x = 35;
	self->_thrust = 0;
	AS3_STORE_FIELD(FlxPoint *, self, self->_playerMidpoint, FlxPoint_new(0, 0));
}

/* Each time an Enemy is recycled (in this game, by the Spawner object) */
/* we call init() on it afterward.  That allows us to set critical parameters */
/* like references to the player object and the ship's new position. */
void Enemy_init(Enemy *self, int32_t xPos, int32_t yPos, FlxGroup *Bullets, FlxEmitter *Gibs, Player *ThePlayer)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(Player *, self, self->_player, ThePlayer);
	AS3_STORE_FIELD(FlxGroup *, self, self->_bullets, Bullets);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_gibs, Gibs);
	FlxObject_reset((FlxObject *)self, (xPos - ((Number)self->width / 2)), (yPos - ((Number)self->height / 2)));
	self->angle = Enemy_angleTowardPlayer((Enemy *)self);
	self->health = 2;
	/* Enemies take 2 shots to kill */
	self->_timer = 0;
	self->_shotClock = 0;
}

/* Called by flixel to help clean up memory. */
void Enemy_destroy(Enemy *self)
{
	AS3_SELF(self);
	SUPER(FlxSprite_destroy((FlxSprite *)self));
	AS3_STORE_FIELD(Player *, self, self->_player, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->_bullets, NULL);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_gibs, NULL);
	V_FlxBasic_destroy(self->_jets);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_jets, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->_playerMidpoint, NULL);
}

/* This is the main flixel update function or loop function. */
/* Most of the enemy's logic or behavior is in this function here. */
void Enemy_update(Enemy *self)
{
	Number da = NAN;
	bool jetsOn = false;
	bool shoot = false;
	Number os = NAN;
	EnemyBullet *b = NULL;
	FlxPoint *_t1;
	AS3_SELF(self);
	/* Then, rotate toward that angle. */
	/* We could rotate instantly toward the player by simply calling: */
	/* angle = angleTowardPlayer(); */
	/* However, we want some less predictable, more wobbly behavior. */
	da = Enemy_angleTowardPlayer((Enemy *)self);
	if (da < self->angle) {
		self->angularAcceleration = (-self->angularDrag);
	} else if (da > self->angle) {
		self->angularAcceleration = self->angularDrag;
	} else {
		self->angularAcceleration = 0;
	}
	/* Figure out if we want the jets on or not. */
	self->_timer += FlxG_elapsed;
	if (self->_timer > 8) {
		self->_timer = 0;
	}
	jetsOn = (self->_timer < 6);
	/* Set the bot's movement speed and direction */
	/* based on angle and whether the jets are on. */
	self->_thrust = FlxU_computeVelocity(self->_thrust, ((jetsOn ? 90 : 0)), AS3_NN(FlxPoint *, self->drag)->x, 60);
	FlxU_rotatePoint(0, self->_thrust, 0, 0, self->angle, self->velocity);
	/* Shooting - three shots every few seconds */
	if (V_FlxObject_onScreen(self, NULL)) {
		shoot = false;
		os = self->_shotClock;
		self->_shotClock += FlxG_elapsed;
		if (((os < 4.0)) && ((self->_shotClock >= 4.0))) {
			self->_shotClock = 0;
			shoot = true;
		} else if (((os < 3.5)) && ((self->_shotClock >= 3.5))) {
			shoot = true;
		} else if (((os < 3.0)) && ((self->_shotClock >= 3.0))) {
			shoot = true;
		}
		/* If we rolled over one of those time thresholds, */
		/* shoot a bullet out along the angle we're currently facing. */
		if (shoot) {
			/* First, recycle a bullet from the bullet pile. */
			/* If there are none, recycle will automatically create one for us. */
			b = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)self->_bullets, &EnemyBullet_class), EnemyBullet);
			/* Then, shoot it from our midpoint out along our angle. */
			_t1 = FlxObject_getMidpoint((FlxObject *)self, self->_point), EnemyBullet_shoot((EnemyBullet *)b, _t1, self->angle);
		}
	}
	/* Then call FlxSprite's update() function, to automate */
	/* our motion and animation and stuff. */
	SUPER(FlxBasic_update((FlxBasic *)self));
	/* Finally, update the jet particles shooting out the back of the ship. */
	if (jetsOn) {
		if (!(AS3_NN(FlxEmitter *, self->_jets)->on)) {
			/* If they're supposed to be on and they're not, */
			/* turn em on and play a little sound. */
			FlxEmitter_start((FlxEmitter *)self->_jets, false, 0.5, 0.01, 0);
			if (V_FlxObject_onScreen(self, NULL)) {
				FlxG_play(Enemy_SndJet, 1.0, false, true);
			}
		}
		/* Then, position the jets at the center of the Enemy, */
		/* and point the jets the opposite way from where we're moving. */
		FlxEmitter_at((FlxEmitter *)self->_jets, (FlxObject *)self);
		FlxEmitter_setXSpeed((FlxEmitter *)self->_jets, ((-(AS3_NN(FlxPoint *, self->velocity)->x)) - 30), ((-(AS3_NN(FlxPoint *, self->velocity)->x)) + 30));
		FlxEmitter_setYSpeed((FlxEmitter *)self->_jets, ((-(AS3_NN(FlxPoint *, self->velocity)->y)) - 30), ((-(AS3_NN(FlxPoint *, self->velocity)->y)) + 30));
	} else {
		/* If jets are supposed to be off, just turn em off. */
		AS3_NN(FlxEmitter *, self->_jets)->on = false;
	}
	/* Finally, update the jet emitter and all its member sprites. */
	V_FlxBasic_update(self->_jets);
}

/* Even though we updated the jets after we updated the Enemy, */
/* we want to draw the jets below the Enemy, so we call _jets.draw() first. */
void Enemy_draw(Enemy *self)
{
	AS3_SELF(self);
	V_FlxBasic_draw(self->_jets);
	SUPER(FlxSprite_draw((FlxSprite *)self));
}

/* This function is called when player bullets hit the Enemy. */
/* The enemy is told to flicker, points are awarded to the player, */
/* and damage is dealt to the Enemy. */
void Enemy_hurt(Enemy *self, Number Damage)
{
	AS3_SELF(self);
	FlxG_play(Enemy_SndHit, 1.0, false, true);
	FlxObject_flicker((FlxObject *)self, 0.2);
	FlxG_score += 10;
	SUPER(FlxObject_hurt((FlxObject *)self, Damage));
}

/* Called to kill the enemy.  A cool sound is played, */
/* the jets are turned off, bits are exploded, and points are rewarded. */
void Enemy_kill(Enemy *self)
{
	AS3_SELF(self);
	if (!self->alive) {
		return;
	}
	FlxG_play(Enemy_SndExplode, 1.0, false, true);
	SUPER(FlxBasic_kill((FlxBasic *)self));
	FlxObject_flicker((FlxObject *)self, 0);
	V_FlxBasic_kill(self->_jets);
	FlxEmitter_at((FlxEmitter *)self->_gibs, (FlxObject *)self);
	FlxEmitter_start((FlxEmitter *)self->_gibs, true, 3, 0, 20);
	FlxG_score += 200;
}

/* A helper function that returns the angle between */
/* the Enemy's midpoint and the player's midpoint. */
Number Enemy_angleTowardPlayer(Enemy *self)
{
	FlxPoint *_t1;
	AS3_SELF(self);
	return (_t1 = FlxObject_getMidpoint((FlxObject *)self, self->_point), FlxU_getAngle(_t1, FlxObject_getMidpoint((FlxObject *)self->_player, self->_playerMidpoint)));
	return NAN;
}

bool Enemy_inited;
void Enemy_static_init(void)
{
	if (Enemy_inited)
		return;
	Enemy_inited = true;
	FlxSprite_static_init();
}
