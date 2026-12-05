/* Mode's lower screen: a map of the level made of its own blocks (the game itself only shows a small part), which can be
   made larger and pulled, the score and how many spawners are left.
   ADAPTATION: Flash has no second screen. */
#include "platform/flash/port_hooks.h"

/* FlxG.state, NULL while the preloader runs (FlxG._game is not made yet: the getter would throw #1009) */
static FlxState *Mode_state(void)
{
	return FlxG__game != NULL ? FlxG__game->_state : NULL;
}

static const uint32_t COLOR_LIGHT = 0xFFD8EBA2u;
static const uint32_t COLOR_MID = 0xFF729954u;
static const uint32_t COLOR_DARK = 0xFF3A5C39u;
static const uint32_t COLOR_BACK = 0xFF131C1Bu;



/* the map: pixels of the screen for one of the world (640 x 640) */
enum { WORLD = 640, MAP_X = 6, MAP_Y = 40, MAP_W = 192, BX = MAP_X + MAP_W - 22, Y0 = MAP_Y, COUNT = 3 };
static const double ZOOMS[COUNT] = {0.3, 0.5, 1};
static MapView view = {0.5};

/* a filled box, cut at the window of the map */
static void box(BitmapData *dst, int x, int y, int w, int h, uint32_t color)
{
	int l = x < MAP_X ? MAP_X : x, t = y < MAP_Y ? MAP_Y : y;
	int r = x + w > MAP_X + MAP_W ? MAP_X + MAP_W : x + w, b = y + h > MAP_Y + MAP_W ? MAP_Y + MAP_W : y + h;
	if (r > l && b > t) {
		PortHooks_rect(dst, l, t, r - l, b - t, color);
	}
}

static void blocks_into(BitmapData *part, const FlxGroup *group, int left, int top)
{
	for (uint32_t i = 0; group != NULL && i < group->members->length; i++) {
		FlxSprite *b = List_getObj(group->members, (int32_t)i);
		if (b != NULL && b->_pixels != NULL && b->x < left + part->width && b->y < top + part->height && b->x + b->width > left && b->y + b->height > top) {
			BitmapData_copyPixels(part, b->_pixels, Rectangle_new(0, 0, b->_pixels->width, b->_pixels->height), Point_new(b->x - left, b->y - top), true);
		}
	}
}

/* the level's blocks at the three sizes: made once for a level */
static void draw_level(BitmapData *dst, const PlayState *ps, int left, int top)
{
	enum { PART = WORLD / 2 };
	static const FlxGroup *of;
	static BitmapData *parts[4], *half, *whole;
	if (of != ps->_blocks) {
		of = ps->_blocks;
		if (half == NULL) {
			for (int i = 0; i < 4; i++) {
				parts[i] = BitmapData_new(PART, PART, false, COLOR_BACK);
			}
			half = BitmapData_new(PART, PART, false, COLOR_BACK);
			whole = BitmapData_new(MAP_W, MAP_W, false, COLOR_BACK);
		}
		for (int i = 0; i < 4; i++) {
			int x = i % 2 * PART, y = i / 2 * PART;
			BitmapData_fillRect(parts[i], Rectangle_new(0, 0, PART, PART), COLOR_BACK);
			blocks_into(parts[i], ps->_blocks, x, y);
			blocks_into(parts[i], ps->_decorations, x, y);
			Matrix m = {0.5, 0, 0, 0.5, x / 2, y / 2};
			BitmapData_draw(half, parts[i], &m, NULL, NULL, NULL, true);
		}
		Matrix m = {(Number)MAP_W / PART, 0, 0, (Number)MAP_W / PART, 0, 0};
		BitmapData_draw(whole, half, &m, NULL, NULL, NULL, true);
	}
	if (view.zoom >= 1) {
		for (int i = 0; i < 4; i++) {
			PortHooks_pictureIn(dst, parts[i], left + i % 2 * PART, top + i / 2 * PART, 1, MAP_X, MAP_Y, MAP_W, MAP_W);
		}
	} else {
		PortHooks_pictureIn(dst, view.zoom >= 0.5 ? half : whole, left, top, 1, MAP_X, MAP_Y, MAP_W, MAP_W);
	}
}

/* one frame of a sheet of the game as a picture */
static BitmapData *cell(const char *image, int x, int size)
{
	BitmapData *b = BitmapData_new(size, size, true, 0);
	BitmapData_copyPixels(b, FlxG_addBitmap(image, false, false, NULL), Rectangle_new(x, 0, size, size), Point_new(0, 0), false);
	return b;
}

/* the things on the map: pictures when it is large, else boxes of these colours */
static void thing(BitmapData *dst, const FlxObject *o, const BitmapData *picture, int size, uint32_t color, int left, int top)
{
	int x = left + (int)((o->x + o->width / 2) * view.zoom), y = top + (int)((o->y + o->height / 2) * view.zoom);
	if (picture != NULL && view.zoom >= 1) {
		PortHooks_pictureIn(dst, picture, x - picture->width / 2, y - picture->height / 2, 1, MAP_X, MAP_Y, MAP_W, MAP_W);
	} else {
		box(dst, x - size / 2, y - size / 2, size, size, color);
	}
}

/* a button of the game's title: its buttons have these colours */
static void pad(BitmapData *dst, int x, int y, int w, int h, const char *label, bool in)
{
	PortHooks_rect(dst, x, y, w, h, COLOR_BACK);
	PortHooks_rect(dst, x + 1, y + 1, w - 2, h - 2, COLOR_DARK);
	PortHooks_rect(dst, x + 2, y + 2, w - 4, h - 4, COLOR_BACK);
	PortHooks_rect(dst, x + 3, y + 3, w - 6, h - 6, in ? COLOR_DARK : COLOR_MID);
	PortHooks_rect(dst, x + 3, y + 3, w - 6, 1, in ? COLOR_BACK : COLOR_LIGHT);
	PortHooks_rect(dst, x + 3, y + h - 4, w - 6, 1, COLOR_DARK);
	PortHooks_text(dst, x, y + (h - 20) / 2, w, label, 16, COLOR_LIGHT, "center", NULL);
}

static int Mode_highest(void)
{
	if (FlxG_scores == NULL || FlxG_scores->length < 1) {
		return 0;
	}
	return (int)any_to_num(List_get(FlxG_scores, 0));
}

/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
	char line[64];
	FlxState *state = Mode_state();
	PortHooks_rect(dst, 0, 0, 320, 240, COLOR_BACK);

	if (state != NULL && as3_is(state, &MenuState_class)) {
		PortHooks_text(dst, 0, 30, 320, "MODE", 32, COLOR_LIGHT, "center", NULL);
		PortHooks_text(dst, 0, 76, 320, "by Adam Atomic      music: dannyB", 8, COLOR_LIGHT, "center", NULL);
		pad(dst, 60, 110, 200, 44, "A : PLAY", false);
		PortHooks_text(dst, 0, 170, 320, "D-Pad run / aim     B jump     Y shoot", 8, COLOR_MID, "center", NULL);
		PortHooks_text(dst, 0, 186, 320, "Wait 10 seconds for a demo.", 8, COLOR_DARK, "center", NULL);
		return true;
	}
	if (state != NULL && as3_is(state, &VictoryState_class)) {
		PortHooks_text(dst, 0, 60, 320, "VICTORY", 32, COLOR_LIGHT, "center", NULL);
		snprintf(line, sizeof line, "SCORE: %d", (int)FlxG_score);
		PortHooks_text(dst, 0, 110, 320, line, 16, COLOR_LIGHT, "center", NULL);
		PortHooks_text(dst, 0, 160, 320, "B or Y : play again", 8, COLOR_MID, "center", NULL);
		return true;
	}
	if (state == NULL || !as3_is(state, &PlayState_class)) {
		return true; /* between states: the empty background */
	}
	PlayState *ps = (PlayState *)state;

	static bool moreWas, lessWas;
	bool more = PortHooks_touchArea(BX - 6, Y0, 32, 30, "#more"), less = PortHooks_touchArea(BX - 6, Y0 + 30, 32, 30, "#less");
	if (more && !moreWas) {
		MapView_zoom(&view, ZOOMS, COUNT, 1);
	}
	if (less && !lessWas) {
		MapView_zoom(&view, ZOOMS, COUNT, -1);
	}
	moreWas = more, lessWas = less;
	static BitmapData *bot, *man, *spawner, *broken;
	if (bot == NULL) {
		bot = cell(Enemy_ImgBot, 0, 16), man = cell(Player_ImgSpaceman, 0, 8), spawner = cell(Spawner_ImgSpawner, 0, 24);
		broken = cell(Spawner_ImgSpawner, 5 * 24, 24);
	}
	const FlxObject *here = ps->_player != NULL ? (const FlxObject *)ps->_player : NULL;
	int left, top;
	PortHooks_map(&view, MAP_X, MAP_Y, MAP_W, MAP_W, WORLD, WORLD, here != NULL ? here->x + 3 : 0, here != NULL ? here->y + 3 : 0, &left, &top);
	PortHooks_text(dst, MAP_X, 24, 160, "LEVEL MAP", 8, COLOR_MID, "left", NULL);
	PortHooks_rect(dst, MAP_X - 2, MAP_Y - 2, MAP_W + 4, MAP_W + 4, COLOR_MID);
	PortHooks_rect(dst, MAP_X - 1, MAP_Y - 1, MAP_W + 2, MAP_W + 2, COLOR_BACK);
	draw_level(dst, ps, left, top);
	int alive = 0, total = 0;
	for (uint32_t i = 0; ps->_spawners != NULL && i < ps->_spawners->members->length; i++) {
		FlxObject *s = List_getObj(ps->_spawners->members, (int32_t)i);
		if (s == NULL) {
			continue;
		}
		total++;
		alive += s->alive;
		thing(dst, s, s->alive ? spawner : broken, (int)(20 * view.zoom), !s->alive ? COLOR_DARK : PortHooks_frame / 16 % 2 ? COLOR_LIGHT : 0xFFFFFFFFu, left, top);
	}
	for (uint32_t i = 0; ps->_enemies != NULL && i < ps->_enemies->members->length; i++) {
		FlxObject *o = List_getObj(ps->_enemies->members, (int32_t)i);
		if (o != NULL && o->exists && o->alive) {
			thing(dst, o, bot, view.zoom < 0.5 ? 3 : 5, 0xFFE05040u, left, top);
		}
	}
	if (here != NULL && here->alive) {
		thing(dst, here, man, view.zoom < 0.5 ? 4 : 5, 0xFFFFFFFFu, left, top);
	}
	if (view.zoom < 1 && FlxG_camera != NULL) { /* the part of the level the upper screen shows */
		int vx = left + (int)(FlxG_camera->scroll->x * view.zoom), vy = top + (int)(FlxG_camera->scroll->y * view.zoom);
		int vw = (int)(FlxG_width * view.zoom), vh = (int)(FlxG_height * view.zoom);
		box(dst, vx, vy, vw, 1, COLOR_LIGHT);
		box(dst, vx, vy + vh - 1, vw, 1, COLOR_LIGHT);
		box(dst, vx, vy, 1, vh, COLOR_LIGHT);
		box(dst, vx + vw - 1, vy, 1, vh, COLOR_LIGHT);
	}
	pad(dst, BX, MAP_Y + 2, 20, 24, "+", view.zoom >= 1);
	pad(dst, BX, MAP_Y + 32, 20, 24, "-", view.zoom < 0.5);

	/* ---- score and spawners ---- */
	PortHooks_text(dst, 208, 24, 110, "SCORE", 8, COLOR_MID, "left", NULL);
	snprintf(line, sizeof line, "%d", (int)FlxG_score);
	PortHooks_text(dst, 208, 34, 110, line, 32, COLOR_LIGHT, "left", NULL);
	if (Mode_highest() != 0) {
		snprintf(line, sizeof line, "HIGHEST: %d", Mode_highest());
		PortHooks_text(dst, 208, 76, 110, line, 8, COLOR_MID, "left", NULL);
	}
	PortHooks_text(dst, 208, 100, 110, "SPAWNERS LEFT", 8, COLOR_MID, "left", NULL);
	for (int i = 0; i < total; i++) {
		PortHooks_picture(dst, i < alive ? spawner : broken, 206 + i % 4 * 26, 110 + i / 4 * 26, 1, 1);
	}
	if (FlxG_score > 0 && FlxG_score < 600) {
		PortHooks_text(dst, 208, 168, 110, "SCORE IS LOW!\nHit something.", 8, 0xFFE05040u, "left", NULL);
	}
	PortHooks_text(dst, 208, 200, 110, "B jump   Y shoot\nUp/Down: aim", 8, COLOR_MID, "left", NULL);
	PortHooks_text(dst, 0, 4, 320, "MODE", 16, COLOR_LIGHT, "center", NULL);
	return true;
}
