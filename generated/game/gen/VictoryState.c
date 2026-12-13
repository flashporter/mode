/* VictoryState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char VictoryState_ImgGibs[] = "data/spawner_gibs.png";
const char VictoryState_SndMenu[] = "data/menu_hit_2.mp3";
static const GameVT VictoryState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)VictoryState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)VictoryState_create,
};
static const As3GcRef VictoryState_gcRefs[] = {
	{(uint16_t)offsetof(VictoryState, cameras), 0},
	{(uint16_t)offsetof(VictoryState, members), 0},
	{(uint16_t)offsetof(VictoryState, _sortIndex), 0},
};
const As3Class VictoryState_class = {
	"VictoryState", &FlxState_class, (void *(*)(void))VictoryState_new,
	.gvt = &VictoryState_gvt,
	.gcRefs = VictoryState_gcRefs,
	.gcRefCount = 3,
};

VictoryState *VictoryState_new(void)
{
	VictoryState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &VictoryState_class;
	self->length = NAN;
	self->_timer = NAN;
	VictoryState_ctor(self);
	return self;
}

void VictoryState_ctor(VictoryState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void VictoryState_create(VictoryState *self)
{
	FlxEmitter *gibs = NULL;
	FlxText *text = NULL;
	AS3_SELF(self);
	self->_timer = 0;
	self->_fading = false;
	FlxG_flash(0xffd8eba2u, 1, any_obj(NULL), false);
	/* Gibs emitted upon death */
	gibs = FlxEmitter_new(0, (-50), 0);
	FlxEmitter_setSize((FlxEmitter *)gibs, FlxG_width, 0);
	FlxEmitter_setXSpeed((FlxEmitter *)gibs, 0, 0);
	FlxEmitter_setYSpeed((FlxEmitter *)gibs, 0, 100);
	FlxEmitter_setRotation((FlxEmitter *)gibs, (-360), 360);
	AS3_NN(FlxEmitter *, gibs)->gravity = 80;
	FlxEmitter_makeParticles((FlxEmitter *)gibs, VictoryState_ImgGibs, 800, 32, true, 0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)gibs);
	FlxEmitter_start((FlxEmitter *)gibs, false, 0, 0.005, 0);
	text = FlxText_new(0, (((Number)FlxG_height / 2) - 35), FlxG_width, AS3_CAT("VICTORY\n\nSCORE: ", as3_num_str(FlxG_score)), true);
	FlxText_setFormat((FlxText *)text, NULL, 16, AS3_UINT(0xd8eba2), "center", 0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)text);
}

void VictoryState_update(VictoryState *self)
{
	AS3_SELF(self);
	SUPER(FlxGroup_update((FlxGroup *)self));
	if (!self->_fading) {
		self->_timer += FlxG_elapsed;
		if (((self->_timer > 0.35)) && (((((self->_timer > 10)) || Input_justPressed((Input *)FlxG_keys, "X")) || Input_justPressed((Input *)FlxG_keys, "C")))) {
			self->_fading = true;
			FlxG_play(VictoryState_SndMenu, 1.0, false, true);
			FlxG_fade(0xff131c1bu, 2, any_fn(self, (void *)VictoryState_onPlay), false);
		}
	}
}

void VictoryState_onPlay(VictoryState *self)
{
	AS3_SELF(self);
	FlxG_switchState((FlxState *)PlayState_new());
}

void VictoryState_static_init(void)
{
}
