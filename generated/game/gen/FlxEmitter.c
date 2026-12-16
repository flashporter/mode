/* org/flixel/FlxEmitter.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxEmitter_gvt = {
	.FlxBasic_destroy = (void *)FlxEmitter_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)FlxEmitter_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxEmitter_kill,
};
static const As3GcRef FlxEmitter_gcRefs[] = {
	{(uint16_t)offsetof(FlxEmitter, cameras), 0},
	{(uint16_t)offsetof(FlxEmitter, members), 0},
	{(uint16_t)offsetof(FlxEmitter, _sortIndex), 0},
	{(uint16_t)offsetof(FlxEmitter, minParticleSpeed), 0},
	{(uint16_t)offsetof(FlxEmitter, maxParticleSpeed), 0},
	{(uint16_t)offsetof(FlxEmitter, particleDrag), 0},
	{(uint16_t)offsetof(FlxEmitter, particleClass), 0},
	{(uint16_t)offsetof(FlxEmitter, _point), 0},
};
const As3Class FlxEmitter_class = {
	"FlxEmitter", &FlxGroup_class, NULL,
	.gvt = &FlxEmitter_gvt,
	.gcRefs = FlxEmitter_gcRefs,
	.gcRefCount = 8,
};

FlxEmitter *FlxEmitter_new(Number X, Number Y, Number Size)
{
	FlxEmitter *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxEmitter_class;
	self->length = NAN;
	self->x = NAN;
	self->y = NAN;
	self->width = NAN;
	self->height = NAN;
	self->minRotation = NAN;
	self->maxRotation = NAN;
	self->gravity = NAN;
	self->frequency = NAN;
	self->lifespan = NAN;
	self->bounce = NAN;
	self->_timer = NAN;
	FlxEmitter_ctor(self, X, Y, Size);
	return self;
}

/**
 * Creates a new <code>FlxEmitter</code> object at a specific position.
 * Does NOT automatically generate or attach particles!
 *
 * @param	X		The X position of the emitter.
 * @param	Y		The Y position of the emitter.
 * @param	Size	Optional, specifies a maximum capacity for this emitter.
 */
void FlxEmitter_ctor(FlxEmitter *self, Number X, Number Y, Number Size)
{
	SUPER(FlxGroup_ctor((FlxGroup *)self, AS3_UINT(Size)));
	self->x = X;
	self->y = Y;
	self->width = 0;
	self->height = 0;
	AS3_STORE_FIELD(FlxPoint *, self, self->minParticleSpeed, FlxPoint_new((-100), (-100)));
	AS3_STORE_FIELD(FlxPoint *, self, self->maxParticleSpeed, FlxPoint_new(100, 100));
	self->minRotation = (-360);
	self->maxRotation = 360;
	self->gravity = 0;
	AS3_STORE_FIELD(const void *, self, self->particleClass, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->particleDrag, FlxPoint_new(0, 0));
	self->frequency = 0.1;
	self->lifespan = 3;
	self->bounce = 0;
	self->_quantity = 0;
	self->_counter = 0;
	self->_explode = true;
	self->on = false;
	AS3_STORE_FIELD(FlxPoint *, self, self->_point, FlxPoint_new(0, 0));
}

/**
 * Clean up memory.
 */
void FlxEmitter_destroy(FlxEmitter *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(FlxPoint *, self, self->minParticleSpeed, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->maxParticleSpeed, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->particleDrag, NULL);
	AS3_STORE_FIELD(const void *, self, self->particleClass, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->_point, NULL);
	SUPER(FlxGroup_destroy((FlxGroup *)self));
}

/**
 * This function generates a new array of particle sprites to attach to the emitter.
 *
 * @param	Graphics		If you opted to not pre-configure an array of FlxSprite objects, you can simply pass in a particle image or sprite sheet.
 * @param	Quantity		The number of particles to generate when using the "create from image" option.
 * @param	BakedRotations	How many frames of baked rotation to use (boosts performance).  Set to zero to not use baked rotations.
 * @param	Multiple		Whether the image in the Graphics param is a single particle or a bunch of particles (if it's a bunch, they need to be square!).
 * @param	Collide			Whether the particles should be flagged as not 'dead' (non-colliding particles are higher performance).  0 means no collisions, 0-1 controls scale of particle's bounding box.
 *
 * @return	This FlxEmitter instance (nice for chaining stuff together, if you're into that).
 */
FlxEmitter *FlxEmitter_makeParticles(FlxEmitter *self, const void *Graphics, uint32_t Quantity, uint32_t BakedRotations, bool Multiple, Number Collide)
{
	uint32_t totalFrames = 0;
	FlxSprite *sprite = NULL;
	uint32_t randomFrame = 0;
	FlxParticle *particle = NULL;
	uint32_t i = 0;
	AS3_SELF(self);
	FlxGroup_set_maxSize((FlxGroup *)self, Quantity);
	totalFrames = 1;
	if (Multiple) {
		sprite = FlxSprite_new(0, 0, NULL);
		FlxSprite_loadGraphic((FlxSprite *)sprite, Graphics, true, false, 0, 0, false);
		totalFrames = AS3_NN(FlxSprite *, sprite)->frames;
		V_FlxBasic_destroy(sprite);
	}
	i = 0;
	while (i < Quantity) {
		if (self->particleClass == NULL) {
			particle = FlxParticle_new();
		} else {
			particle = AS3_ANY_TO(FlxParticle *, as3_newv(self->particleClass, 0, NULL), &FlxParticle_class);
		}
		if (Multiple) {
			randomFrame = AS3_UINT((FlxG_random() * totalFrames));
			if ((int64_t)BakedRotations > (int64_t)0) {
				FlxSprite_loadRotatedGraphic((FlxSprite *)particle, Graphics, BakedRotations, (int32_t)(randomFrame), false, false);
			} else {
				FlxSprite_loadGraphic((FlxSprite *)particle, Graphics, true, false, 0, 0, false);
				FlxSprite_set_frame((FlxSprite *)particle, randomFrame);
			}
		} else {
			if ((int64_t)BakedRotations > (int64_t)0) {
				FlxSprite_loadRotatedGraphic((FlxSprite *)particle, Graphics, BakedRotations, (-1), false, false);
			} else {
				FlxSprite_loadGraphic((FlxSprite *)particle, Graphics, false, false, 0, 0, false);
			}
		}
		if (Collide > 0) {
			AS3_NN(FlxParticle *, particle)->width *= Collide;
			AS3_NN(FlxParticle *, particle)->height *= Collide;
			FlxSprite_centerOffsets((FlxSprite *)particle, false);
		} else {
			AS3_NN(FlxParticle *, particle)->allowCollisions = FlxObject_NONE;
		}
		AS3_NN(FlxParticle *, particle)->exists = false;
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)particle);
		i++;
	}
	return self;
	return NULL;
}

/**
 * Called automatically by the game loop, decides when to launch particles and when to "die".
 */
void FlxEmitter_update(FlxEmitter *self)
{
	uint32_t i = 0;
	uint32_t l = 0;
	AS3_SELF(self);
	if (self->on) {
		if (self->_explode) {
			self->on = false;
			i = 0;
			l = self->_quantity;
			if ((((int64_t)l <= (int64_t)0)) || ((l > self->length))) {
				l = AS3_UINT(self->length);
			}
			while (i < l) {
				FlxEmitter_emitParticle((FlxEmitter *)self);
				i++;
			}
			self->_quantity = 0;
		} else {
			self->_timer += FlxG_elapsed;
			while ((((self->frequency > 0)) && ((self->_timer > self->frequency))) && self->on) {
				self->_timer -= self->frequency;
				FlxEmitter_emitParticle((FlxEmitter *)self);
				if ((((int64_t)self->_quantity > (int64_t)0)) && ((++self->_counter >= self->_quantity))) {
					self->on = false;
					self->_quantity = 0;
				}
			}
		}
	}
	SUPER(FlxGroup_update((FlxGroup *)self));
}

/**
 * Call this function to turn off all the particles and the emitter.
 */
void FlxEmitter_kill(FlxEmitter *self)
{
	AS3_SELF(self);
	self->on = false;
	SUPER(FlxGroup_kill((FlxGroup *)self));
}

/**
 * Call this function to start emitting particles.
 *
 * @param	Explode		Whether the particles should all burst out at once.
 * @param	Lifespan	How long each particle lives once emitted. 0 = forever.
 * @param	Frequency	Ignored if Explode is set to true. Frequency is how often to emit a particle. 0 = never emit, 0.1 = 1 particle every 0.1 seconds, 5 = 1 particle every 5 seconds.
 * @param	Quantity	How many particles to launch. 0 = "all of the particles".
 */
void FlxEmitter_start(FlxEmitter *self, bool Explode, Number Lifespan, Number Frequency, uint32_t Quantity)
{
	AS3_SELF(self);
	FlxBasic_revive((FlxBasic *)self);
	self->visible = true;
	self->on = true;
	self->_explode = Explode;
	self->lifespan = Lifespan;
	self->frequency = Frequency;
	self->_quantity = (uint32_t)(((int64_t)self->_quantity + Quantity));
	self->_counter = 0;
	self->_timer = 0;
}

/**
 * This function can be used both internally and externally to emit the next particle.
 */
void FlxEmitter_emitParticle(FlxEmitter *self)
{
	FlxParticle *particle = NULL;
	Number _t1;
	Number _t2;
	Number _t3;
	FlxPoint *_t4;
	Number _t5;
	FlxPoint *_t6;
	Number _t7;
	FlxParticle *_t8;
	Number _t9;
	FlxParticle *_t10;
	AS3_SELF(self);
	particle = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)self, &FlxParticle_class), FlxParticle);
	AS3_NN(FlxParticle *, particle)->lifespan = self->lifespan;
	AS3_NN(FlxParticle *, particle)->elasticity = self->bounce;
	_t2 = (_t1 = (self->x - (AS3_SAR(AS3_INT(AS3_NN(FlxParticle *, particle)->width), 1))), (_t1 + (FlxG_random() * self->width))), FlxObject_reset((FlxObject *)particle, _t2, (_t3 = (self->y - (AS3_SAR(AS3_INT(AS3_NN(FlxParticle *, particle)->height), 1))), (_t3 + (FlxG_random() * self->height))));
	AS3_NN(FlxParticle *, particle)->visible = true;
	if (AS3_NN(FlxPoint *, self->minParticleSpeed)->x != AS3_NN(FlxPoint *, self->maxParticleSpeed)->x) {
		_t4 = AS3_NN(FlxParticle *, particle)->velocity, AS3_NN(FlxPoint *, _t4)->x = (_t5 = AS3_NN(FlxPoint *, self->minParticleSpeed)->x, (_t5 + (FlxG_random() * ((AS3_NN(FlxPoint *, self->maxParticleSpeed)->x - AS3_NN(FlxPoint *, self->minParticleSpeed)->x)))));
	} else {
		AS3_NN(FlxPoint *, AS3_NN(FlxParticle *, particle)->velocity)->x = AS3_NN(FlxPoint *, self->minParticleSpeed)->x;
	}
	if (AS3_NN(FlxPoint *, self->minParticleSpeed)->y != AS3_NN(FlxPoint *, self->maxParticleSpeed)->y) {
		_t6 = AS3_NN(FlxParticle *, particle)->velocity, AS3_NN(FlxPoint *, _t6)->y = (_t7 = AS3_NN(FlxPoint *, self->minParticleSpeed)->y, (_t7 + (FlxG_random() * ((AS3_NN(FlxPoint *, self->maxParticleSpeed)->y - AS3_NN(FlxPoint *, self->minParticleSpeed)->y)))));
	} else {
		AS3_NN(FlxPoint *, AS3_NN(FlxParticle *, particle)->velocity)->y = AS3_NN(FlxPoint *, self->minParticleSpeed)->y;
	}
	AS3_NN(FlxPoint *, AS3_NN(FlxParticle *, particle)->acceleration)->y = self->gravity;
	if (self->minRotation != self->maxRotation) {
		_t8 = particle, AS3_NN(FlxParticle *, _t8)->angularVelocity = (_t9 = self->minRotation, (_t9 + (FlxG_random() * ((self->maxRotation - self->minRotation)))));
	} else {
		AS3_NN(FlxParticle *, particle)->angularVelocity = self->minRotation;
	}
	if (AS3_NN(FlxParticle *, particle)->angularVelocity != 0) {
		_t10 = particle, AS3_NN(FlxParticle *, _t10)->angle = ((FlxG_random() * 360) - 180);
	}
	AS3_NN(FlxPoint *, AS3_NN(FlxParticle *, particle)->drag)->x = AS3_NN(FlxPoint *, self->particleDrag)->x;
	AS3_NN(FlxPoint *, AS3_NN(FlxParticle *, particle)->drag)->y = AS3_NN(FlxPoint *, self->particleDrag)->y;
	FlxParticle_onEmit((FlxParticle *)particle);
}

/**
 * A more compact way of setting the width and height of the emitter.
 *
 * @param	Width	The desired width of the emitter (particles are spawned randomly within these dimensions).
 * @param	Height	The desired height of the emitter.
 */
void FlxEmitter_setSize(FlxEmitter *self, uint32_t Width, uint32_t Height)
{
	AS3_SELF(self);
	self->width = (Number)(Width);
	self->height = (Number)(Height);
}

/**
 * A more compact way of setting the X velocity range of the emitter.
 *
 * @param	Min		The minimum value for this range.
 * @param	Max		The maximum value for this range.
 */
void FlxEmitter_setXSpeed(FlxEmitter *self, Number Min, Number Max)
{
	AS3_SELF(self);
	AS3_NN(FlxPoint *, self->minParticleSpeed)->x = Min;
	AS3_NN(FlxPoint *, self->maxParticleSpeed)->x = Max;
}

/**
 * A more compact way of setting the Y velocity range of the emitter.
 *
 * @param	Min		The minimum value for this range.
 * @param	Max		The maximum value for this range.
 */
void FlxEmitter_setYSpeed(FlxEmitter *self, Number Min, Number Max)
{
	AS3_SELF(self);
	AS3_NN(FlxPoint *, self->minParticleSpeed)->y = Min;
	AS3_NN(FlxPoint *, self->maxParticleSpeed)->y = Max;
}

/**
 * A more compact way of setting the angular velocity constraints of the emitter.
 *
 * @param	Min		The minimum value for this range.
 * @param	Max		The maximum value for this range.
 */
void FlxEmitter_setRotation(FlxEmitter *self, Number Min, Number Max)
{
	AS3_SELF(self);
	self->minRotation = Min;
	self->maxRotation = Max;
}

/**
 * Change the emitter's midpoint to match the midpoint of a <code>FlxObject</code>.
 *
 * @param	Object		The <code>FlxObject</code> that you want to sync up with.
 */
void FlxEmitter_at(FlxEmitter *self, FlxObject *Object)
{
	AS3_SELF(self);
	FlxObject_getMidpoint((FlxObject *)Object, self->_point);
	self->x = (AS3_NN(FlxPoint *, self->_point)->x - (AS3_SAR(AS3_INT(self->width), 1)));
	self->y = (AS3_NN(FlxPoint *, self->_point)->y - (AS3_SAR(AS3_INT(self->height), 1)));
}

void FlxEmitter_static_init(void)
{
}
