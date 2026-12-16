/* MenuState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */

const char MenuState_ImgEnemy[] = "data/bot.png";
const char MenuState_ImgGibs[] = "data/spawner_gibs.png";
const char MenuState_ImgCursor[] = "data/cursor.png";
const char MenuState_SndHit[] = "data/menu_hit.mp3";
const char MenuState_SndHit2[] = "data/menu_hit_2.mp3";
const char MenuState_Attract1[] = "data/attract1.fgr";
const char MenuState_Attract2[] = "data/attract2.fgr";
static const GameVT MenuState_gvt = {
	.FlxBasic_destroy = (void *)MenuState_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)MenuState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)MenuState_create,
};
static const As3GcRef MenuState_gcRefs[] = {
	{(uint16_t)offsetof(MenuState, cameras), 0},
	{(uint16_t)offsetof(MenuState, members), 0},
	{(uint16_t)offsetof(MenuState, _sortIndex), 0},
	{(uint16_t)offsetof(MenuState, gibs), 0},
	{(uint16_t)offsetof(MenuState, playButton), 0},
	{(uint16_t)offsetof(MenuState, title1), 0},
	{(uint16_t)offsetof(MenuState, title2), 0},
	{(uint16_t)offsetof(MenuState, pathFollower), 0},
	{(uint16_t)offsetof(MenuState, testPath), 0},
};
const As3Class MenuState_class = {
	"MenuState", &FlxState_class, (void *(*)(void))MenuState_new,
	.gvt = &MenuState_gvt,
	.gcRefs = MenuState_gcRefs,
	.gcRefCount = 9,
};

MenuState *MenuState_new(void)
{
	MenuState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MenuState_class;
	self->length = NAN;
	self->timer = NAN;
	MenuState_ctor(self);
	return self;
}

void MenuState_ctor(MenuState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void MenuState_create(MenuState *self)
{
	FlxSave *save = NULL;
	Number _t1;
	AS3_SELF(self);
	FlxG_set_bgColor(0xff131c1bu);
	/* Simple use of flixel save game object. */
	/* Tracks number of times the game has been played. */
	save = FlxSave_new();
	if (FlxSave_bind((FlxSave *)save, "Mode")) {
		if (any_is_null(dyn_get_site(&_dx1, NULL, AS3_NN(FlxSave *, save)->data, "plays"))) {
			dyn_set_site(&_dx2, NULL, AS3_NN(FlxSave *, save)->data, "plays", any_as_prim(any_num(0), 'n'));
		} else {
			_t1 = any_to_num(dyn_get_site(&_dx3, NULL, AS3_NN(FlxSave *, save)->data, "plays")), dyn_set_site(&_dx3, NULL, AS3_NN(FlxSave *, save)->data, "plays", any_num(((+(any_to_num(dyn_get_site(&_dx3, NULL, AS3_NN(FlxSave *, save)->data, "plays")))) + 1))), _t1;
		}
		FlxG_log(any_str(AS3_CAT("Number of plays: ", any_to_str(dyn_get_site(&_dx4, NULL, AS3_NN(FlxSave *, save)->data, "plays")))));
		/* save.erase(); */
		FlxSave_close((FlxSave *)save, 0, any_obj(NULL));
	}
	/* All the bits that blow up when the text smooshes together */
	AS3_STORE_FIELD(FlxEmitter *, self, self->gibs, FlxEmitter_new((((Number)FlxG_width / 2) - 50), (((Number)FlxG_height / 2) - 10), 0));
	FlxEmitter_setSize((FlxEmitter *)self->gibs, 100, 30);
	FlxEmitter_setYSpeed((FlxEmitter *)self->gibs, (-200), (-20));
	FlxEmitter_setRotation((FlxEmitter *)self->gibs, (-720), 720);
	AS3_NN(FlxEmitter *, self->gibs)->gravity = 100;
	FlxEmitter_makeParticles((FlxEmitter *)self->gibs, MenuState_ImgGibs, 650, 32, true, 0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->gibs);
	/* the letters "mo" */
	AS3_STORE_FIELD(FlxText *, self, self->title1, FlxText_new((Number)(((int64_t)FlxG_width + 16)), ((Number)FlxG_height / 3), 64, "mo", true));
	FlxText_set_size(self->title1, 32);
	V_FlxSprite_set_color(self->title1, AS3_UINT(0x3a5c39));
	AS3_NN(FlxText *, self->title1)->antialiasing = true;
	AS3_NN(FlxPoint *, AS3_NN(FlxText *, self->title1)->velocity)->x = (-(Number)FlxG_width);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->title1);
	/* the letters "de" */
	AS3_STORE_FIELD(FlxText *, self, self->title2, FlxText_new((-60), AS3_NN(FlxText *, self->title1)->y, AS3_UINT(AS3_NN(FlxText *, self->title1)->width), "de", true));
	FlxText_set_size(self->title2, FlxText_get_size(self->title1));
	V_FlxSprite_set_color(self->title2, V_FlxSprite_get_color(self->title1));
	AS3_NN(FlxText *, self->title2)->antialiasing = AS3_NN(FlxText *, self->title1)->antialiasing;
	AS3_NN(FlxPoint *, AS3_NN(FlxText *, self->title2)->velocity)->x = (Number)(FlxG_width);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->title2);
	self->fading = false;
	self->timer = 0;
	self->attractMode = false;
	/*silly path following test
	 pathFollower = new FlxSprite(-20,-20,ImgEnemy);
	 testPath = new FlxPath();
	 add(pathFollower);//*/
	Mouse_show((Mouse *)FlxG_mouse, MenuState_ImgCursor, 2, 0, 0);
}

void MenuState_destroy(MenuState *self)
{
	AS3_SELF(self);
	SUPER(FlxGroup_destroy((FlxGroup *)self));
	AS3_STORE_FIELD(FlxEmitter *, self, self->gibs, NULL);
	AS3_STORE_FIELD(FlxButton *, self, self->playButton, NULL);
	AS3_STORE_FIELD(FlxText *, self, self->title1, NULL);
	AS3_STORE_FIELD(FlxText *, self, self->title2, NULL);
	/*silly path following test
	 testPath.destroy();//*/
}

void MenuState_update(MenuState *self)
{
	FlxText *text = NULL;
	FlxButton *flixelButton = NULL;
	FlxButton *dannyButton = NULL;
	FlxText *_t1;
	FlxText *_t2;
	Number _t3;
	Number _t4;
	Number _t5;
	Number _t6;
	const char *_t7;
	AS3_SELF(self);
	/*silly path following test code
	 if(FlxG.mouse.justPressed() && FlxG.keys.SPACE)
	 {
	 timer = 0;
	 testPath.addPoint(FlxG.mouse);
	 if(pathFollower.path == null)
	 pathFollower.followPath(testPath,100,FlxObject.PATH_LOOP_FORWARD,true);
	 }//*/
	SUPER(FlxGroup_update((FlxGroup *)self));
	if (AS3_NN(FlxText *, self->title2)->x > ((AS3_NN(FlxText *, self->title1)->x + AS3_NN(FlxText *, self->title1)->width) - 4)) {
		/* Once mo and de cross each other, fix their positions */
		AS3_NN(FlxText *, self->title2)->x = ((AS3_NN(FlxText *, self->title1)->x + AS3_NN(FlxText *, self->title1)->width) - 4);
		AS3_NN(FlxPoint *, AS3_NN(FlxText *, self->title1)->velocity)->x = 0;
		AS3_NN(FlxPoint *, AS3_NN(FlxText *, self->title2)->velocity)->x = 0;
		/* Then, play a cool sound, change their color, and blow up pieces everywhere */
		FlxG_play(MenuState_SndHit, 1.0, false, true);
		FlxG_flash(0xffd8eba2u, 0.5, any_obj(NULL), false);
		FlxG_shake(0.035, 0.5, any_obj(NULL), true, 0);
		V_FlxSprite_set_color(self->title1, AS3_UINT(0xd8eba2));
		V_FlxSprite_set_color(self->title2, AS3_UINT(0xd8eba2));
		FlxEmitter_start((FlxEmitter *)self->gibs, true, 5, 0.1, 0);
		_t1 = self->title1, AS3_NN(FlxText *, _t1)->angle = ((FlxG_random() * 30) - 15);
		_t2 = self->title2, AS3_NN(FlxText *, _t2)->angle = ((FlxG_random() * 30) - 15);
		/* Then we're going to add the text and buttons and things that appear */
		/* If we were hip we'd use our own button animations, but we'll just recolor */
		/* the stock ones for now instead. */
		text = FlxText_new((((Number)FlxG_width / 2) - 50), (((Number)FlxG_height / 3) + 39), 100, "by Adam Atomic", true);
		FlxText_set_alignment(text, "center");
		V_FlxSprite_set_color(text, AS3_UINT(0x3a5c39));
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)text);
		flixelButton = FlxButton_new((((Number)FlxG_width / 2) - 40), (((Number)FlxG_height / 3) + 54), "flixel.org", any_fn(self, (void *)MenuState_onFlixel));
		V_FlxSprite_set_color((FlxSprite *)flixelButton, 0xff729954u);
		V_FlxSprite_set_color(AS3_NN(FlxButton *, flixelButton)->label, 0xffd8eba2u);
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)flixelButton);
		dannyButton = FlxButton_new(AS3_NN(FlxButton *, flixelButton)->x, (AS3_NN(FlxButton *, flixelButton)->y + 22), "music: dannyB", any_fn(self, (void *)MenuState_onDanny));
		V_FlxSprite_set_color((FlxSprite *)dannyButton, V_FlxSprite_get_color(flixelButton));
		V_FlxSprite_set_color(AS3_NN(FlxButton *, dannyButton)->label, V_FlxSprite_get_color(AS3_NN(FlxButton *, flixelButton)->label));
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)dannyButton);
		text = (_t3 = (((Number)FlxG_width / 2) - 40), _t4 = (((Number)FlxG_height / 3) + 139), FlxText_new(_t3, _t4, 80, NativeText_lang("MenuState.update#5", "X+C TO PLAY"), true));
		V_FlxSprite_set_color(text, AS3_UINT(0x729954));
		FlxText_set_alignment(text, "center");
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)text);
		AS3_STORE_FIELD(FlxButton *, self, self->playButton, (_t5 = AS3_NN(FlxButton *, flixelButton)->x, _t6 = (AS3_NN(FlxButton *, flixelButton)->y + 82), _t7 = NativeText_lang("MenuState.update#7", "CLICK HERE"), FlxButton_new(_t5, _t6, _t7, any_fn(self, (void *)MenuState_onPlay))));
		V_FlxSprite_set_color((FlxSprite *)self->playButton, V_FlxSprite_get_color(flixelButton));
		V_FlxSprite_set_color(AS3_NN(FlxButton *, self->playButton)->label, V_FlxSprite_get_color(AS3_NN(FlxButton *, flixelButton)->label));
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->playButton);
	}
	/* X + C were pressed, fade out and change to play state. */
	/* OR, if we sat on the menu too long, launch the attract mode instead! */
	self->timer += FlxG_elapsed;
	if (self->timer >= 10) {
		/* go into demo mode if no buttons are pressed for 10 seconds */
		self->attractMode = true;
	}
	if (!self->fading && ((((AS3_NN(Keyboard *, FlxG_keys)->X && AS3_NN(Keyboard *, FlxG_keys)->C)) || self->attractMode))) {
		self->fading = true;
		FlxG_play(MenuState_SndHit2, 1.0, false, true);
		FlxG_flash(0xffd8eba2u, 0.5, any_obj(NULL), false);
		FlxG_fade(0xff131c1bu, 1, any_fn(self, (void *)MenuState_onFade), false);
	}
}

/* These are all "event handlers", or "callbacks". */
/* These first three are just called when the */
/* corresponding buttons are pressed with the mouse. */
void MenuState_onFlixel(MenuState *self)
{
	AS3_SELF(self);
	FlxU_openURL("http://flixel.org");
}

void MenuState_onDanny(MenuState *self)
{
	AS3_SELF(self);
	FlxU_openURL("http://dbsoundworks.com");
}

void MenuState_onPlay(MenuState *self)
{
	AS3_SELF(self);
	AS3_NN(FlxButton *, self->playButton)->exists = false;
	FlxG_play(MenuState_SndHit2, 1.0, false, true);
}

/* This function is passed to FlxG.fade() when we are ready to go to the next game state. */
/* When FlxG.fade() finishes, it will call this, which in turn will either load */
/* up a game demo/replay, or let the player start playing, depending on user input. */
void MenuState_onFade(MenuState *self)
{
	const char *_t1;
	FlxState *_t2;
	AS3_SELF(self);
	if (self->attractMode) {
		_t1 = as3_obj_str((((FlxG_random() < 0.5)) ? (Embed_bytes(MenuState_Attract1)) : (Embed_bytes(MenuState_Attract2)))), _t2 = (FlxState *)PlayState_new(), FlxG_loadReplay(_t1, _t2, LIST(any_str("ANY")), 22, any_fn(self, (void *)MenuState_onDemoComplete));
	} else {
		FlxG_switchState((FlxState *)PlayState_new());
	}
}

/* This function is called by FlxG.loadReplay() when the replay finishes. */
/* Here, we initiate another fade effect. */
void MenuState_onDemoComplete(MenuState *self)
{
	AS3_SELF(self);
	FlxG_fade(0xff131c1bu, 1, any_fn(self, (void *)MenuState_onDemoFaded), false);
}

/* Finally, we have another function called by FlxG.fade(), this time */
/* in relation to the callback above.  It stops the replay, and resets the game */
/* once the gameplay demo has faded out. */
void MenuState_onDemoFaded(MenuState *self)
{
	AS3_SELF(self);
	FlxG_stopReplay();
	FlxG_resetGame();
}

void MenuState_static_init(void)
{
}
