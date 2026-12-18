/* PlayState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char PlayState_ImgTech[] = "data/tech_tiles.png";
const char PlayState_ImgDirtTop[] = "data/dirt_top.png";
const char PlayState_ImgDirt[] = "data/dirt.png";
const char PlayState_SndMode[] = "data/mode.mp3";
const char PlayState_SndCount[] = "data/countdown.mp3";
const char PlayState_ImgGibs[] = "data/gibs.png";
const char PlayState_ImgSpawnerGibs[] = "data/spawner_gibs.png";
const char PlayState_ImgMiniFrame[] = "data/miniframe.png";
static const GameVT PlayState_gvt = {
	.FlxBasic_destroy = (void *)PlayState_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState_create,
};
static const As3GcRef PlayState_gcRefs[] = {
	{(uint16_t)offsetof(PlayState, cameras), 0},
	{(uint16_t)offsetof(PlayState, members), 0},
	{(uint16_t)offsetof(PlayState, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState, _blocks), 0},
	{(uint16_t)offsetof(PlayState, _decorations), 0},
	{(uint16_t)offsetof(PlayState, _bullets), 0},
	{(uint16_t)offsetof(PlayState, _player), 0},
	{(uint16_t)offsetof(PlayState, _enemies), 0},
	{(uint16_t)offsetof(PlayState, _spawners), 0},
	{(uint16_t)offsetof(PlayState, _enemyBullets), 0},
	{(uint16_t)offsetof(PlayState, _littleGibs), 0},
	{(uint16_t)offsetof(PlayState, _bigGibs), 0},
	{(uint16_t)offsetof(PlayState, _hud), 0},
	{(uint16_t)offsetof(PlayState, _gunjam), 0},
	{(uint16_t)offsetof(PlayState, _objects), 0},
	{(uint16_t)offsetof(PlayState, _hazards), 0},
	{(uint16_t)offsetof(PlayState, _score), 0},
	{(uint16_t)offsetof(PlayState, _score2), 0},
};
const As3Class PlayState_class = {
	"PlayState", &FlxState_class, (void *(*)(void))PlayState_new,
	.gvt = &PlayState_gvt,
	.gcRefs = PlayState_gcRefs,
	.gcRefCount = 18,
};

PlayState *PlayState_new(void)
{
	PlayState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState_class;
	self->length = NAN;
	self->_scoreTimer = NAN;
	self->_jamTimer = NAN;
	PlayState_ctor(self);
	return self;
}

void PlayState_ctor(PlayState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void PlayState_create(PlayState *self)
{
	AS3_SELF(self);
	Mouse_hide((Mouse *)FlxG_mouse);
	/* Here we are creating a pool of 100 little metal bits that can be exploded. */
	/* We will recycle the crap out of these! */
	AS3_STORE_FIELD(FlxEmitter *, self, self->_littleGibs, FlxEmitter_new(0, 0, 0));
	FlxEmitter_setXSpeed((FlxEmitter *)self->_littleGibs, (-150), 150);
	FlxEmitter_setYSpeed((FlxEmitter *)self->_littleGibs, (-200), 0);
	FlxEmitter_setRotation((FlxEmitter *)self->_littleGibs, (-720), (-720));
	AS3_NN(FlxEmitter *, self->_littleGibs)->gravity = 350;
	AS3_NN(FlxEmitter *, self->_littleGibs)->bounce = 0.5;
	FlxEmitter_makeParticles((FlxEmitter *)self->_littleGibs, PlayState_ImgGibs, 100, 10, true, 0.5);
	/* Next we create a smaller pool of larger metal bits for exploding. */
	AS3_STORE_FIELD(FlxEmitter *, self, self->_bigGibs, FlxEmitter_new(0, 0, 0));
	FlxEmitter_setXSpeed((FlxEmitter *)self->_bigGibs, (-200), 200);
	FlxEmitter_setYSpeed((FlxEmitter *)self->_bigGibs, (-300), 0);
	FlxEmitter_setRotation((FlxEmitter *)self->_bigGibs, (-720), (-720));
	AS3_NN(FlxEmitter *, self->_bigGibs)->gravity = 350;
	AS3_NN(FlxEmitter *, self->_bigGibs)->bounce = 0.35;
	FlxEmitter_makeParticles((FlxEmitter *)self->_bigGibs, PlayState_ImgSpawnerGibs, 50, 20, true, 0.5);
	/* Then we'll set up the rest of our object groups or pools */
	AS3_STORE_FIELD(FlxGroup *, self, self->_blocks, FlxGroup_new(0));
	AS3_STORE_FIELD(FlxGroup *, self, self->_decorations, FlxGroup_new(0));
	AS3_STORE_FIELD(FlxGroup *, self, self->_enemies, FlxGroup_new(0));
	AS3_STORE_FIELD(FlxGroup *, self, self->_spawners, FlxGroup_new(0));
	AS3_STORE_FIELD(FlxGroup *, self, self->_hud, FlxGroup_new(0));
	AS3_STORE_FIELD(FlxGroup *, self, self->_enemyBullets, FlxGroup_new(0));
	AS3_STORE_FIELD(FlxGroup *, self, self->_bullets, FlxGroup_new(0));
	/* Now that we have references to the bullets and metal bits, */
	/* we can create the player object. */
	AS3_STORE_FIELD(Player *, self, self->_player, Player_new(316, 300, self->_bullets, self->_littleGibs));
	/* This refers to a custom function down at the bottom of the file */
	/* that creates all our level geometry with a total size of 640x480. */
	/* This in turn calls buildRoom() a bunch of times, which in turn */
	/* is responsible for adding the spawners and spawn-cameras. */
	PlayState_generateLevel((PlayState *)self);
	/* Add bots and spawners after we add blocks to the state, */
	/* so that they're drawn on top of the level, and so that */
	/* the bots are drawn on top of both the blocks + the spawners. */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_spawners);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_littleGibs);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_bigGibs);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_blocks);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_decorations);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_enemies);
	/* Then we add the player and set up the scrolling camera, */
	/* which will automatically set the boundaries of the world. */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_player);
	FlxCamera_setBounds((FlxCamera *)FlxG_camera, 0, 0, 640, 640, true);
	FlxCamera_follow((FlxCamera *)FlxG_camera, (FlxObject *)self->_player, FlxCamera_STYLE_PLATFORMER);
	/* We add the bullets to the scene here, */
	/* so they're drawn on top of pretty much everything */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_enemyBullets);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_bullets);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_hud);
	/* Finally we are going to sort things into a couple of helper groups. */
	/* We don't add these groups to the state, we just use them for collisions later! */
	AS3_STORE_FIELD(FlxGroup *, self, self->_hazards, FlxGroup_new(0));
	FlxGroup_add((FlxGroup *)self->_hazards, (FlxBasic *)self->_enemyBullets);
	FlxGroup_add((FlxGroup *)self->_hazards, (FlxBasic *)self->_spawners);
	FlxGroup_add((FlxGroup *)self->_hazards, (FlxBasic *)self->_enemies);
	AS3_STORE_FIELD(FlxGroup *, self, self->_objects, FlxGroup_new(0));
	FlxGroup_add((FlxGroup *)self->_objects, (FlxBasic *)self->_enemyBullets);
	FlxGroup_add((FlxGroup *)self->_objects, (FlxBasic *)self->_bullets);
	FlxGroup_add((FlxGroup *)self->_objects, (FlxBasic *)self->_enemies);
	FlxGroup_add((FlxGroup *)self->_objects, (FlxBasic *)self->_player);
	FlxGroup_add((FlxGroup *)self->_objects, (FlxBasic *)self->_littleGibs);
	FlxGroup_add((FlxGroup *)self->_objects, (FlxBasic *)self->_bigGibs);
	/* From here on out we are making objects for the HUD, */
	/* that is, the player score, number of spawners left, etc. */
	/* First, we'll create a text field for the current score */
	AS3_STORE_FIELD(FlxText *, self, self->_score, FlxText_new(((Number)FlxG_width / 4), 0, AS3_UINT(((Number)FlxG_width / 2)), NULL, true));
	FlxText_setFormat((FlxText *)self->_score, NULL, 16, AS3_UINT(0xd8eba2), "center", AS3_UINT(0x131c1b));
	FlxGroup_add((FlxGroup *)self->_hud, (FlxBasic *)self->_score);
	if ((int64_t)(List_length(AS3_NN(As3List *, FlxG_scores))) < (int64_t)2) {
		List_push(AS3_NN(As3List *, FlxG_scores), any_num(0));
		List_push(AS3_NN(As3List *, FlxG_scores), any_num(0));
	}
	/* Then for the player's highest and last scores */
	if (FlxG_score > any_to_num(List_get(FlxG_scores, 0))) {
		List_set(FlxG_scores, 0, any_num(FlxG_score));
	}
	if (!any_eq(List_get(FlxG_scores, 0), any_num(0))) {
		AS3_STORE_FIELD(FlxText *, self, self->_score2, FlxText_new(((Number)FlxG_width / 2), 0, AS3_UINT(((Number)FlxG_width / 2)), NULL, true));
		FlxText_setFormat((FlxText *)self->_score2, NULL, 8, AS3_UINT(0xd8eba2), "right", FlxText_get_shadow(self->_score));
		FlxGroup_add((FlxGroup *)self->_hud, (FlxBasic *)self->_score2);
		FlxText_set_text(self->_score2, AS3_CAT("HIGHEST: ", any_to_str(List_get(FlxG_scores, 0)), "\nLAST: ", as3_num_str(FlxG_score)));
	}
	FlxG_score = 0;
	self->_scoreTimer = 0;
	/* Then we create the "gun jammed" notification */
	AS3_STORE_FIELD(FlxGroup *, self, self->_gunjam, FlxGroup_new(0));
	FlxGroup_add((FlxGroup *)self->_gunjam, (FlxBasic *)FlxSprite_makeGraphic((FlxSprite *)(FlxSprite_new(0, (Number)(((int64_t)FlxG_height - 22)), NULL)), FlxG_width, 24, 0xff131c1bu, false, NULL));
	FlxGroup_add((FlxGroup *)self->_gunjam, (FlxBasic *)FlxText_setFormat((FlxText *)(FlxText_new(0, (Number)(((int64_t)FlxG_height - 22)), FlxG_width, "GUN IS JAMMED", true)), NULL, 16, AS3_UINT(0xd8eba2), "center", 0));
	AS3_NN(FlxGroup *, self->_gunjam)->visible = false;
	FlxGroup_add((FlxGroup *)self->_hud, (FlxBasic *)self->_gunjam);
	/* After we add all the objects to the HUD, we can go through */
	/* and set any property we want on all the objects we added */
	/* with this sweet function.  In this case, we want to set */
	/* the scroll factors to zero, to make sure the HUD doesn't */
	/* wiggle around while we play. */
	FlxGroup_setAll((FlxGroup *)self->_hud, "scrollFactor", any_obj(FlxPoint_new(0, 0)), true);
	FlxGroup_setAll((FlxGroup *)self->_hud, "cameras", any_obj(LIST(any_obj(FlxG_camera))), true);
	FlxG_playMusic(PlayState_SndMode, 1.0);
	FlxG_flash(0xff131c1bu, 1, any_obj(NULL), false);
	self->_fading = false;
	/* Debugger Watch examples */
	FlxG_watch(any_obj(self->_player), "x", NULL);
	FlxG_watch(any_obj(self->_player), "y", NULL);
	FlxG_watch(any_class(&FlxG_class), "score", NULL);
}

void PlayState_destroy(PlayState *self)
{
	AS3_SELF(self);
	SUPER(FlxGroup_destroy((FlxGroup *)self));
	AS3_STORE_FIELD(FlxGroup *, self, self->_blocks, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->_decorations, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->_bullets, NULL);
	AS3_STORE_FIELD(Player *, self, self->_player, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->_enemies, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->_spawners, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->_enemyBullets, NULL);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_littleGibs, NULL);
	AS3_STORE_FIELD(FlxEmitter *, self, self->_bigGibs, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->_hud, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->_gunjam, NULL);
	/* meta groups, to help speed up collisions */
	AS3_STORE_FIELD(FlxGroup *, self, self->_objects, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->_hazards, NULL);
	/* HUD/User Interface stuff */
	AS3_STORE_FIELD(FlxText *, self, self->_score, NULL);
	AS3_STORE_FIELD(FlxText *, self, self->_score2, NULL);
}

void PlayState_update(PlayState *self)
{
	uint32_t oldScore = 0;
	bool scoreChanged = false;
	Number volume = NAN;
	FlxText *_t1;
	const char *_t2;
	AS3_SELF(self);
	/* save off the current score and update the game state */
	oldScore = AS3_UINT(FlxG_score);
	SUPER(FlxGroup_update((FlxGroup *)self));
	/* collisions with environment */
	FlxG_collide((FlxBasic *)self->_blocks, (FlxBasic *)self->_objects, any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->_hazards, (FlxBasic *)self->_player, any_fn(self, (void *)PlayState_overlapped), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->_bullets, (FlxBasic *)self->_hazards, any_fn(self, (void *)PlayState_overlapped), any_obj(NULL));
	/* check to see if the player scored any points this frame */
	scoreChanged = ((int64_t)oldScore != (int64_t)FlxG_score);
	/* Jammed message */
	if (Input_justPressed((Input *)FlxG_keys, "C") && FlxObject_get_flickering((FlxObject *)self->_player)) {
		self->_jamTimer = 1;
		AS3_NN(FlxGroup *, self->_gunjam)->visible = true;
	}
	if (self->_jamTimer > 0) {
		if (!(FlxObject_get_flickering((FlxObject *)self->_player))) {
			self->_jamTimer = 0;
		}
		self->_jamTimer -= FlxG_elapsed;
		if (self->_jamTimer < 0) {
			AS3_NN(FlxGroup *, self->_gunjam)->visible = false;
		}
	}
	if (!self->_fading) {
		/* Score + countdown stuffs */
		if (scoreChanged) {
			self->_scoreTimer = 2;
		}
		self->_scoreTimer -= FlxG_elapsed;
		if (self->_scoreTimer < 0) {
			if (FlxG_score > 0) {
				if (FlxG_score > 100) {
					FlxG_score -= 100;
				} else {
					FlxG_score = 0;
					V_FlxBasic_kill(self->_player);
				}
				self->_scoreTimer = 1;
				scoreChanged = true;
				/* Play loud beeps if your score is low */
				volume = 0.35;
				if (FlxG_score < 600) {
					volume = 1.0;
				}
				FlxG_play(PlayState_SndCount, volume, false, true);
			}
		}
		/* Fade out to victory screen stuffs */
		if (FlxGroup_countLiving((FlxGroup *)self->_spawners) <= 0) {
			self->_fading = true;
			FlxG_fade(0xffd8eba2u, 3, any_fn(self, (void *)PlayState_onVictory), false);
		}
	}
	/* actually update score text if it changed */
	if (scoreChanged) {
		if (!(AS3_NN(Player *, self->_player)->alive)) {
			FlxG_score = 0;
		}
		_t1 = self->_score, FlxText_set_text(_t1, (_t2 = as3_num_toString(FlxG_score, 10)));
	}
}

/* This is an overlap callback function, triggered by the calls to FlxU.overlap(). */
void PlayState_overlapped(PlayState *self, FlxSprite *Sprite1, FlxSprite *Sprite2)
{
	AS3_SELF(self);
	if ((as3_is((void *)Sprite1, &EnemyBullet_class)) || (as3_is((void *)Sprite1, &Bullet_class))) {
		V_FlxBasic_kill(Sprite1);
	}
	V_FlxObject_hurt(Sprite2, 1);
}

/* A FlxG.fade callback, like in MenuState. */
void PlayState_onVictory(PlayState *self)
{
	AS3_SELF(self);
	FlxSound_stop((FlxSound *)FlxG_music);
	FlxG_switchState((FlxState *)VictoryState_new());
}

/* These next two functions look crazy, but all they're doing is generating */
/* the level structure and placing the enemy spawners. */
void PlayState_generateLevel(PlayState *self)
{
	uint32_t r = 0;
	FlxTileblock *b = NULL;
	AS3_SELF(self);
	r = 160;
	/* First, we create the walls, ceiling and floors: */
	b = FlxTileblock_new(0, 0, 640, 16);
	FlxTileblock_loadTiles((FlxTileblock *)b, PlayState_ImgTech, 0, 0, 0);
	FlxGroup_add((FlxGroup *)self->_blocks, (FlxBasic *)b);
	b = FlxTileblock_new(0, 16, 16, (uint32_t)(((int64_t)640 - 16)));
	FlxTileblock_loadTiles((FlxTileblock *)b, PlayState_ImgTech, 0, 0, 0);
	FlxGroup_add((FlxGroup *)self->_blocks, (FlxBasic *)b);
	b = FlxTileblock_new((int32_t)(uint32_t)(((int64_t)640 - 16)), 16, 16, (uint32_t)(((int64_t)640 - 16)));
	FlxTileblock_loadTiles((FlxTileblock *)b, PlayState_ImgTech, 0, 0, 0);
	FlxGroup_add((FlxGroup *)self->_blocks, (FlxBasic *)b);
	b = FlxTileblock_new(16, (int32_t)(uint32_t)(((int64_t)640 - 24)), (uint32_t)(((int64_t)640 - 32)), 8);
	FlxTileblock_loadTiles((FlxTileblock *)b, PlayState_ImgDirtTop, 0, 0, 0);
	FlxGroup_add((FlxGroup *)self->_blocks, (FlxBasic *)b);
	b = FlxTileblock_new(16, (int32_t)(uint32_t)(((int64_t)640 - 16)), (uint32_t)(((int64_t)640 - 32)), 16);
	FlxTileblock_loadTiles((FlxTileblock *)b, PlayState_ImgDirt, 0, 0, 0);
	FlxGroup_add((FlxGroup *)self->_blocks, (FlxBasic *)b);
	/* Then we split the game world up into a 4x4 grid, */
	/* and generate some blocks in each area.  Some grid spaces */
	/* also get a spawner! */
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 0)), AS3_UINT(((Number)r * 0)), true);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 1)), AS3_UINT(((Number)r * 0)), false);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 2)), AS3_UINT(((Number)r * 0)), false);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 3)), AS3_UINT(((Number)r * 0)), true);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 0)), AS3_UINT(((Number)r * 1)), true);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 1)), AS3_UINT(((Number)r * 1)), false);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 2)), AS3_UINT(((Number)r * 1)), false);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 3)), AS3_UINT(((Number)r * 1)), true);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 0)), AS3_UINT(((Number)r * 2)), false);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 1)), AS3_UINT(((Number)r * 2)), false);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 2)), AS3_UINT(((Number)r * 2)), false);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 3)), AS3_UINT(((Number)r * 2)), false);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 0)), AS3_UINT(((Number)r * 3)), true);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 1)), AS3_UINT(((Number)r * 3)), false);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 2)), AS3_UINT(((Number)r * 3)), false);
	PlayState_buildRoom((PlayState *)self, AS3_UINT(((Number)r * 3)), AS3_UINT(((Number)r * 3)), true);
}

/* Just plops down a spawner and some blocks - haphazard and crappy atm but functional! */
void PlayState_buildRoom(PlayState *self, uint32_t RX, uint32_t RY, bool Spawners)
{
	uint32_t rw = 0;
	uint32_t sx = 0;
	uint32_t sy = 0;
	uint32_t numBlocks = 0;
	uint32_t maxW = 0;
	uint32_t minW = 0;
	uint32_t maxH = 0;
	uint32_t minH = 0;
	uint32_t bx = 0;
	uint32_t by = 0;
	uint32_t bw = 0;
	uint32_t bh = 0;
	bool check = false;
	uint32_t i = 0;
	FlxTileblock *b = NULL;
	Spawner *sp = NULL;
	FlxCamera *camera = NULL;
	uint32_t _t1;
	uint32_t _t2;
	int32_t _t3;
	int32_t _t4;
	AS3_SELF(self);
	/* first place the spawn point (if necessary) */
	rw = 20;
	if (Spawners) {
		sx = AS3_UINT((2 + (FlxG_random() * (((int64_t)rw - 7)))));
		sy = AS3_UINT((2 + (FlxG_random() * (((int64_t)rw - 7)))));
	}
	/* then place a bunch of blocks */
	numBlocks = AS3_UINT((3 + (FlxG_random() * 4)));
	if (!Spawners) {
		numBlocks++;
	}
	maxW = 10;
	minW = 2;
	maxH = 8;
	minH = 1;
	for (i = 0; i < numBlocks; i++) {
		do {
			/* keep generating different specs if they overlap the spawner */
			bw = AS3_UINT((_t1 = minW, (_t1 + (FlxG_random() * (((int64_t)maxW - minW))))));
			bh = AS3_UINT((_t2 = minH, (_t2 + (FlxG_random() * (((int64_t)maxH - minH))))));
			bx = AS3_UINT((_t3 = (-1), (_t3 + (FlxG_random() * (((int64_t)((int64_t)rw + 1) - bw))))));
			by = AS3_UINT((_t4 = (-1), (_t4 + (FlxG_random() * (((int64_t)((int64_t)rw + 1) - bh))))));
			if (Spawners) {
				check = (((((((int64_t)sx > (int64_t)((int64_t)bx + bw))) || (((int64_t)((int64_t)sx + 3) < (int64_t)bx))) || (((int64_t)sy > (int64_t)((int64_t)by + bh)))) || (((int64_t)((int64_t)sy + 3) < (int64_t)by))));
			} else {
				check = true;
			}
		} while (!check);
		b = FlxTileblock_new(AS3_INT((RX + ((Number)bx * 8))), AS3_INT((RY + ((Number)by * 8))), AS3_UINT(((Number)bw * 8)), AS3_UINT(((Number)bh * 8)));
		FlxTileblock_loadTiles((FlxTileblock *)b, PlayState_ImgTech, 0, 0, 0);
		FlxGroup_add((FlxGroup *)self->_blocks, (FlxBasic *)b);
		/* If the block has room, add some non-colliding "dirt" graphics for variety */
		if ((((int64_t)bw >= (int64_t)4)) && (((int64_t)bh >= (int64_t)5))) {
			b = FlxTileblock_new(AS3_INT(((RX + ((Number)bx * 8)) + 8)), AS3_INT((RY + ((Number)by * 8))), AS3_UINT((((Number)bw * 8) - 16)), 8);
			FlxTileblock_loadTiles((FlxTileblock *)b, PlayState_ImgDirtTop, 0, 0, 0);
			FlxGroup_add((FlxGroup *)self->_decorations, (FlxBasic *)b);
			b = FlxTileblock_new(AS3_INT(((RX + ((Number)bx * 8)) + 8)), AS3_INT(((RY + ((Number)by * 8)) + 8)), AS3_UINT((((Number)bw * 8) - 16)), AS3_UINT((((Number)bh * 8) - 24)));
			FlxTileblock_loadTiles((FlxTileblock *)b, PlayState_ImgDirt, 0, 0, 0);
			FlxGroup_add((FlxGroup *)self->_decorations, (FlxBasic *)b);
		}
	}
	if (Spawners) {
		/* Finally actually add the spawner */
		sp = Spawner_new(AS3_INT((RX + ((Number)sx * 8))), AS3_INT((RY + ((Number)sy * 8))), self->_bigGibs, self->_enemies, self->_enemyBullets, self->_littleGibs, self->_player);
		FlxGroup_add((FlxGroup *)self->_spawners, (FlxBasic *)sp);
		/* Then create a dedicated camera to watch the spawner */
		FlxGroup_add((FlxGroup *)self->_hud, (FlxBasic *)FlxSprite_new((3 + (((AS3_NN(FlxGroup *, self->_spawners)->length - 1)) * 16)), 3, PlayState_ImgMiniFrame));
		camera = FlxCamera_new(AS3_INT((10 + (((AS3_NN(FlxGroup *, self->_spawners)->length - 1)) * 32))), 10, 24, 24, 1);
		FlxCamera_follow((FlxCamera *)camera, (FlxObject *)sp, FlxCamera_STYLE_LOCKON);
		FlxG_addCamera(camera);
	}
}

void PlayState_static_init(void)
{
}
