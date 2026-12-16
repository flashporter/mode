/* org/flixel/FlxTilemap.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */

const char FlxTilemap_ImgAuto[] = "org/flixel/data/autotiles.png";
const char FlxTilemap_ImgAutoAlt[] = "org/flixel/data/autotiles_alt.png";
uint32_t FlxTilemap_OFF = 0;
uint32_t FlxTilemap_AUTO = 1;
uint32_t FlxTilemap_ALT = 2;

static const GameVT FlxTilemap_gvt = {
	.FlxBasic_destroy = (void *)FlxTilemap_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxTilemap_update,
	.FlxBasic_postUpdate = (void *)FlxObject_postUpdate,
	.FlxBasic_draw = (void *)FlxTilemap_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxObject_overlaps = (void *)FlxTilemap_overlaps,
	.FlxObject_overlapsAt = (void *)FlxTilemap_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxTilemap_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxObject_onScreen,
	.FlxObject_hurt = (void *)FlxObject_hurt,
};
static const As3GcRef FlxTilemap_gcRefs[] = {
	{(uint16_t)offsetof(FlxTilemap, cameras), 0},
	{(uint16_t)offsetof(FlxTilemap, velocity), 0},
	{(uint16_t)offsetof(FlxTilemap, acceleration), 0},
	{(uint16_t)offsetof(FlxTilemap, drag), 0},
	{(uint16_t)offsetof(FlxTilemap, maxVelocity), 0},
	{(uint16_t)offsetof(FlxTilemap, scrollFactor), 0},
	{(uint16_t)offsetof(FlxTilemap, _point), 0},
	{(uint16_t)offsetof(FlxTilemap, _rect), 0},
	{(uint16_t)offsetof(FlxTilemap, last), 0},
	{(uint16_t)offsetof(FlxTilemap, path), 0},
	{(uint16_t)offsetof(FlxTilemap, _flashPoint), 0},
	{(uint16_t)offsetof(FlxTilemap, _flashRect), 0},
	{(uint16_t)offsetof(FlxTilemap, _tiles), 0},
	{(uint16_t)offsetof(FlxTilemap, _buffers), 0},
	{(uint16_t)offsetof(FlxTilemap, _data), 0},
	{(uint16_t)offsetof(FlxTilemap, _rects), 0},
	{(uint16_t)offsetof(FlxTilemap, _tileObjects), 0},
	{(uint16_t)offsetof(FlxTilemap, _debugTileNotSolid), 0},
	{(uint16_t)offsetof(FlxTilemap, _debugTilePartial), 0},
	{(uint16_t)offsetof(FlxTilemap, _debugTileSolid), 0},
	{(uint16_t)offsetof(FlxTilemap, _debugRect), 0},
};
const As3Class FlxTilemap_class = {
	"FlxTilemap", &FlxObject_class, (void *(*)(void))FlxTilemap_new,
	.gvt = &FlxTilemap_gvt,
	.gcRefs = FlxTilemap_gcRefs,
	.gcRefCount = 21,
};

FlxTilemap *FlxTilemap_new(void)
{
	if (!FlxTilemap_inited)
		FlxTilemap_static_init();
	FlxTilemap *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxTilemap_class;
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
	FlxTilemap_ctor(self);
	return self;
}

/**
 * The tilemap constructor just initializes some basic variables.
 */
void FlxTilemap_ctor(FlxTilemap *self)
{
	SUPER(FlxObject_ctor((FlxObject *)self, 0, 0, 0, 0));
	self->auto_ = FlxTilemap_OFF;
	self->widthInTiles = 0;
	self->heightInTiles = 0;
	self->totalTiles = 0;
	AS3_STORE_FIELD(As3List *, self, self->_buffers, List_new());
	AS3_STORE_FIELD(Point *, self, self->_flashPoint, Point_alloc(0, 0));
	AS3_STORE_FIELD(Rectangle *, self, self->_flashRect, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_data, NULL);
	self->_tileWidth = 0;
	self->_tileHeight = 0;
	AS3_STORE_FIELD(As3List *, self, self->_rects, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->_tiles, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_tileObjects, NULL);
	self->immovable = true;
	AS3_STORE_FIELD(As3List *, self, self->cameras, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->_debugTileNotSolid, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->_debugTilePartial, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->_debugTileSolid, NULL);
	AS3_STORE_FIELD(Rectangle *, self, self->_debugRect, NULL);
	self->_lastVisualDebug = FlxG_visualDebug;
	self->_startingIndex = 0;
}

/**
 * Clean up memory.
 */
void FlxTilemap_destroy(FlxTilemap *self)
{
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	As3List *_t3;
	uint32_t _t4;
	AS3_SELF(self);
	AS3_STORE_FIELD(Point *, self, self->_flashPoint, NULL);
	AS3_STORE_FIELD(Rectangle *, self, self->_flashRect, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->_tiles, NULL);
	i = 0;
	l = AS3_NN(As3List *, self->_tileObjects)->length;
	while (i < l) {
		V_FlxBasic_destroy((AS3_AS(any_to_inst((_t1 = self->_tileObjects, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxTile)));
	}
	AS3_STORE_FIELD(As3List *, self, self->_tileObjects, NULL);
	i = 0;
	l = AS3_NN(As3List *, self->_buffers)->length;
	while (i < l) {
		FlxTilemapBuffer_destroy((FlxTilemapBuffer *)(AS3_AS(any_to_inst((_t3 = self->_buffers, _t4 = i++, List_get(_t3, (int32_t)(_t4)))), FlxTilemapBuffer)));
	}
	AS3_STORE_FIELD(As3List *, self, self->_buffers, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_data, NULL);
	AS3_STORE_FIELD(As3List *, self, self->_rects, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->_debugTileNotSolid, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->_debugTilePartial, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->_debugTileSolid, NULL);
	AS3_STORE_FIELD(Rectangle *, self, self->_debugRect, NULL);
	SUPER(FlxObject_destroy((FlxObject *)self));
}

/**
 * Load the tilemap with string data and a tile graphic.
 *
 * @param	MapData			A string of comma and line-return delineated indices indicating what order the tiles should go in.
 * @param	TileGraphic		All the tiles you want to use, arranged in a strip corresponding to the numbers in MapData.
 * @param	TileWidth		The width of your tiles (e.g. 8) - defaults to height of the tile graphic if unspecified.
 * @param	TileHeight		The height of your tiles (e.g. 8) - defaults to width if unspecified.
 * @param	AutoTile		Whether to load the map using an automatic tile placement algorithm.  Setting this to either AUTO or ALT will override any values you put for StartingIndex, DrawIndex, or CollideIndex.
 * @param	StartingIndex	Used to sort of insert empty tiles in front of the provided graphic.  Default is 0, usually safest ot leave it at that.  Ignored if AutoTile is set.
 * @param	DrawIndex		Initializes all tile objects equal to and after this index as visible. Default value is 1.  Ignored if AutoTile is set.
 * @param	CollideIndex	Initializes all tile objects equal to and after this index as allowCollisions = ANY.  Default value is 1.  Ignored if AutoTile is set.  Can override and customize per-tile-type collision behavior using <code>setTileProperties()</code>.
 *
 * @return	A pointer this instance of FlxTilemap, for chaining as usual :)
 */
FlxTilemap *FlxTilemap_loadMap(FlxTilemap *self, const char *MapData, const void *TileGraphic, uint32_t TileWidth, uint32_t TileHeight, uint32_t AutoTile, uint32_t StartingIndex, uint32_t DrawIndex, uint32_t CollideIndex)
{
	As3List *columns = NULL;
	As3List *rows = NULL;
	uint32_t row = 0;
	uint32_t column = 0;
	uint32_t i = 0;
	uint32_t l = 0;
	uint32_t ac = 0;
	As3List *_t1;
	uint32_t _t2;
	As3List *_t3;
	uint32_t _t4;
	As3List *_t5;
	uint32_t _t6;
	FlxTile *_t7;
	AS3_SELF(self);
	self->auto_ = AutoTile;
	self->_startingIndex = StartingIndex;
	/* Figure out the map dimensions based on the data string */
	rows = as3_str_split(AS3_NN(const char *, MapData), "\n", 0x7fffffff);
	self->heightInTiles = AS3_NN(As3List *, rows)->length;
	AS3_STORE_FIELD(As3List *, self, self->_data, List_new());
	row = 0;
	while (row < self->heightInTiles) {
		columns = as3_split_nums((_t1 = rows, _t2 = row++, List_get(_t1, (int32_t)(_t2))), ",", NULL);
		if ((int64_t)(AS3_NN(As3List *, columns)->length) <= (int64_t)1) {
			self->heightInTiles = (uint32_t)(((int64_t)self->heightInTiles - 1));
			continue;
		}
		if ((int64_t)self->widthInTiles == (int64_t)0) {
			self->widthInTiles = AS3_NN(As3List *, columns)->length;
		}
		column = 0;
		while (column < self->widthInTiles) {
			column = List_pushShorts(AS3_NN(As3List *, self->_data), columns, column, self->widthInTiles);
			if (!(column < self->widthInTiles)) {
				break;
			}
			List_push(AS3_NN(As3List *, self->_data), any_num(AS3_UINT(any_to_num((_t3 = columns, _t4 = column++, List_get(_t3, (int32_t)(_t4)))))));
		}
	}
	/* Pre-process the map data if it's auto-tiled */
	self->totalTiles = AS3_UINT(((Number)self->widthInTiles * self->heightInTiles));
	if (self->auto_ > FlxTilemap_OFF) {
		self->_startingIndex = 1;
		DrawIndex = 1;
		CollideIndex = 1;
		i = 0;
		while (i < self->totalTiles) {
			FlxTilemap_autoTile((FlxTilemap *)self, i++);
		}
	}
	/* Figure out the size of the tiles */
	AS3_STORE_FIELD(BitmapData *, self, self->_tiles, FlxG_addBitmap(TileGraphic, false, false, NULL));
	self->_tileWidth = TileWidth;
	if ((int64_t)self->_tileWidth == (int64_t)0) {
		self->_tileWidth = AS3_UINT(self->_tiles->height);
	}
	self->_tileHeight = TileHeight;
	if ((int64_t)self->_tileHeight == (int64_t)0) {
		self->_tileHeight = self->_tileWidth;
	}
	/* create some tile objects that we'll use for overlap checks (one for each tile) */
	i = 0;
	l = AS3_UINT(((((Number)self->_tiles->width / self->_tileWidth)) * (((Number)self->_tiles->height / self->_tileHeight))));
	if (self->auto_ > FlxTilemap_OFF) {
		l++;
	}
	AS3_STORE_FIELD(As3List *, self, self->_tileObjects, List_newLength((Number)(l)));
	while (i < l) {
		_t5 = self->_tileObjects, _t6 = i, _t7 = FlxTile_new(self, i, (Number)(self->_tileWidth), (Number)(self->_tileHeight), ((i >= DrawIndex)), (((i >= CollideIndex)) ? self->allowCollisions : FlxObject_NONE)), List_set(_t5, (int32_t)(_t6), any_obj(_t7));
		i++;
	}
	/* create debug tiles for rendering bounding boxes on demand */
	AS3_STORE_FIELD(BitmapData *, self, self->_debugTileNotSolid, FlxTilemap_makeDebugTile((FlxTilemap *)self, FlxG_BLUE));
	AS3_STORE_FIELD(BitmapData *, self, self->_debugTilePartial, FlxTilemap_makeDebugTile((FlxTilemap *)self, FlxG_PINK));
	AS3_STORE_FIELD(BitmapData *, self, self->_debugTileSolid, FlxTilemap_makeDebugTile((FlxTilemap *)self, FlxG_GREEN));
	AS3_STORE_FIELD(Rectangle *, self, self->_debugRect, Rectangle_alloc(0, 0, (Number)(self->_tileWidth), (Number)(self->_tileHeight)));
	/* Then go through and create the actual map */
	self->width = ((Number)self->widthInTiles * self->_tileWidth);
	self->height = ((Number)self->heightInTiles * self->_tileHeight);
	AS3_STORE_FIELD(As3List *, self, self->_rects, List_newLength((Number)(self->totalTiles)));
	i = 0;
	while (i < self->totalTiles) {
		FlxTilemap_updateTile((FlxTilemap *)self, i++);
	}
	return self;
	return NULL;
}

/**
 * Internal function to clean up the map loading code.
 * Just generates a wireframe box the size of a tile with the specified color.
 */
BitmapData *FlxTilemap_makeDebugTile(FlxTilemap *self, uint32_t Color)
{
	BitmapData *debugTile = NULL;
	Graphics *gfx = NULL;
	BitmapData *_t1;
	Matrix *_t2;
	AS3_SELF(self);
	debugTile = BitmapData_new((int32_t)(self->_tileWidth), (int32_t)(self->_tileHeight), true, 0);
	gfx = FlxG_flashGfx;
	Graphics_clear((Graphics *)gfx);
	Graphics_moveTo((Graphics *)gfx, 0, 0);
	Graphics_lineStyle((Graphics *)gfx, 1, Color, 0.5, false, "normal", NULL, NULL, 3);
	Graphics_lineTo((Graphics *)gfx, (Number)(((int64_t)self->_tileWidth - 1)), 0);
	Graphics_lineTo((Graphics *)gfx, (Number)(((int64_t)self->_tileWidth - 1)), (Number)(((int64_t)self->_tileHeight - 1)));
	Graphics_lineTo((Graphics *)gfx, 0, (Number)(((int64_t)self->_tileHeight - 1)));
	Graphics_lineTo((Graphics *)gfx, 0, 0);
	_t1 = debugTile, _t2 = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix)), DisplayObject_drawOnto((DisplayObject *)FlxG_flashGfxSprite, _t1, false, _t2, false, as3_copy((ColorTransform[]){{1, 1, 1, 1, 0, 0, 0, 0}}, sizeof(ColorTransform)), NULL, NULL, false);
	return debugTile;
	return NULL;
}

/**
 * Main logic loop for tilemap is pretty simple,
 * just checks to see if visual debug got turned on.
 * If it did, the tilemap is flagged as dirty so it
 * will be redrawn with debug info on the next draw call.
 */
void FlxTilemap_update(FlxTilemap *self)
{
	AS3_SELF(self);
	if (self->_lastVisualDebug != FlxG_visualDebug) {
		self->_lastVisualDebug = FlxG_visualDebug;
		FlxTilemap_setDirty((FlxTilemap *)self, true);
	}
}

/**
 * Internal function that actually renders the tilemap to the tilemap buffer.  Called by draw().
 *
 * @param	Buffer		The <code>FlxTilemapBuffer</code> you are rendering to.
 * @param	Camera		The related <code>FlxCamera</code>, mainly for scroll values.
 */
void FlxTilemap_drawTilemap(FlxTilemap *self, FlxTilemapBuffer *Buffer, FlxCamera *Camera)
{
	int32_t screenXInTiles = 0;
	int32_t screenYInTiles = 0;
	uint32_t screenRows = 0;
	uint32_t screenColumns = 0;
	int32_t rowIndex = 0;
	uint32_t row = 0;
	uint32_t column = 0;
	uint32_t columnIndex = 0;
	FlxTile *tile = NULL;
	BitmapData *debugTile = NULL;
	FlxPoint *_t1;
	FlxPoint *_t2;
	AS3_SELF(self);
	FlxTilemapBuffer_fill((FlxTilemapBuffer *)Buffer, 0);
	/* Copy tile images into the tile buffer */
	_t1 = self->_point, AS3_NN(FlxPoint *, _t1)->x = (AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->x * AS3_NN(FlxPoint *, self->scrollFactor)->x)) - self->x);
	/* modified from getScreenXY() */
	_t2 = self->_point, AS3_NN(FlxPoint *, _t2)->y = (AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->y * AS3_NN(FlxPoint *, self->scrollFactor)->y)) - self->y);
	screenXInTiles = AS3_INT(((Number)((AS3_NN(FlxPoint *, self->_point)->x + ((((AS3_NN(FlxPoint *, self->_point)->x > 0)) ? 0.0000001 : (-0.0000001))))) / self->_tileWidth));
	screenYInTiles = AS3_INT(((Number)((AS3_NN(FlxPoint *, self->_point)->y + ((((AS3_NN(FlxPoint *, self->_point)->y > 0)) ? 0.0000001 : (-0.0000001))))) / self->_tileHeight));
	screenRows = AS3_NN(FlxTilemapBuffer *, Buffer)->rows;
	screenColumns = AS3_NN(FlxTilemapBuffer *, Buffer)->columns;
	/* Bound the upper left corner */
	if (screenXInTiles < 0) {
		screenXInTiles = 0;
	}
	if (screenXInTiles > ((int64_t)self->widthInTiles - screenColumns)) {
		screenXInTiles = (int32_t)(uint32_t)(((int64_t)self->widthInTiles - screenColumns));
	}
	if (screenYInTiles < 0) {
		screenYInTiles = 0;
	}
	if (screenYInTiles > ((int64_t)self->heightInTiles - screenRows)) {
		screenYInTiles = (int32_t)(uint32_t)(((int64_t)self->heightInTiles - screenRows));
	}
	rowIndex = AS3_INT((((Number)screenYInTiles * self->widthInTiles) + screenXInTiles));
	self->_flashPoint->y = 0;
	row = 0;
	while (row < screenRows) {
		columnIndex = AS3_UINT(rowIndex);
		column = 0;
		self->_flashPoint->x = 0;
		while (column < screenColumns) {
			AS3_STORE_FIELD(Rectangle *, self, self->_flashRect, ((Rectangle *)((void *)List_getObj(self->_rects, (int32_t)(columnIndex)))));
			if (self->_flashRect != NULL) {
				BitmapData_copyPixels((BitmapData *)(FlxTilemapBuffer_get_pixels(Buffer)), (const BitmapData *)self->_tiles, (*self->_flashRect), (*self->_flashPoint), true);
				if (FlxG_visualDebug && !self->ignoreDrawDebug) {
					tile = AS3_ANY_TO(FlxTile *, dyn_index_in(NULL, any_obj(self->_tileObjects), List_get(self->_data, (int32_t)(columnIndex))), &FlxTile_class);
					if (tile != NULL) {
						if (AS3_NN(FlxTile *, tile)->allowCollisions <= FlxObject_NONE) {
							debugTile = self->_debugTileNotSolid;
						/* blue */
						} else if (AS3_NN(FlxTile *, tile)->allowCollisions != (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_ANY))) {
							debugTile = self->_debugTilePartial;
						} else {
							/* pink */
							debugTile = self->_debugTileSolid;
						}
						/* green */
						BitmapData_copyPixels((BitmapData *)(FlxTilemapBuffer_get_pixels(Buffer)), (const BitmapData *)debugTile, (*self->_debugRect), (*self->_flashPoint), true);
					}
				}
			}
			self->_flashPoint->x += self->_tileWidth;
			column++;
			columnIndex++;
		}
		rowIndex = (int32_t)(uint32_t)(((int64_t)rowIndex + self->widthInTiles));
		self->_flashPoint->y += self->_tileHeight;
		row++;
	}
	AS3_NN(FlxTilemapBuffer *, Buffer)->x = ((Number)screenXInTiles * self->_tileWidth);
	AS3_NN(FlxTilemapBuffer *, Buffer)->y = ((Number)screenYInTiles * self->_tileHeight);
}

/**
 * Draws the tilemap buffers to the cameras and handles flickering.
 */
void FlxTilemap_draw(FlxTilemap *self)
{
	FlxCamera *camera = NULL;
	FlxTilemapBuffer *buffer = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	FlxTilemapBuffer *_t3;
	As3List *_t4;
	uint32_t _t5;
	FlxPoint *_t6;
	Number _t7;
	FlxPoint *_t8;
	Number _t9;
	Point *_t10;
	Number _t11;
	Point *_t12;
	Number _t13;
	AS3_SELF(self);
	if (self->_flickerTimer != 0) {
		self->_flicker = !self->_flicker;
		if (self->_flicker) {
			return;
		}
	}
	if (self->cameras == NULL) {
		AS3_STORE_FIELD(As3List *, self, self->cameras, FlxG_cameras);
	}
	i = 0;
	l = AS3_NN(As3List *, self->cameras)->length;
	while (i < l) {
		camera = AS3_ITEM_TO(FlxCamera *, List_get(self->cameras, (int32_t)(i)), List_getObj(self->cameras, (int32_t)(i)), &FlxCamera_class);
		if (any_is_null(List_get(self->_buffers, (int32_t)(i)))) {
			_t1 = self->_buffers, _t2 = i, _t3 = FlxTilemapBuffer_new((Number)(self->_tileWidth), (Number)(self->_tileHeight), self->widthInTiles, self->heightInTiles, camera), List_set(_t1, (int32_t)(_t2), any_obj(_t3));
		}
		buffer = AS3_AS(any_to_inst((_t4 = self->_buffers, _t5 = i++, List_get(_t4, (int32_t)(_t5)))), FlxTilemapBuffer);
		if (!(AS3_NN(FlxTilemapBuffer *, buffer)->dirty)) {
			_t6 = self->_point, AS3_NN(FlxPoint *, _t6)->x = ((_t7 = self->x, (_t7 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, camera)->scroll)->x * AS3_NN(FlxPoint *, self->scrollFactor)->x)))) + AS3_NN(FlxTilemapBuffer *, buffer)->x);
			/* copied from getScreenXY() */
			_t8 = self->_point, AS3_NN(FlxPoint *, _t8)->y = ((_t9 = self->y, (_t9 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, camera)->scroll)->y * AS3_NN(FlxPoint *, self->scrollFactor)->y)))) + AS3_NN(FlxTilemapBuffer *, buffer)->y);
			AS3_NN(FlxTilemapBuffer *, buffer)->dirty = (((((AS3_NN(FlxPoint *, self->_point)->x > 0)) || ((AS3_NN(FlxPoint *, self->_point)->y > 0))) || (((AS3_NN(FlxPoint *, self->_point)->x + AS3_NN(FlxTilemapBuffer *, buffer)->width) < AS3_NN(FlxCamera *, camera)->width))) || (((AS3_NN(FlxPoint *, self->_point)->y + AS3_NN(FlxTilemapBuffer *, buffer)->height) < AS3_NN(FlxCamera *, camera)->height)));
		}
		if (AS3_NN(FlxTilemapBuffer *, buffer)->dirty) {
			FlxTilemap_drawTilemap((FlxTilemap *)self, buffer, camera);
			AS3_NN(FlxTilemapBuffer *, buffer)->dirty = false;
		}
		_t10 = self->_flashPoint, _t10->x = ((_t11 = self->x, (_t11 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, camera)->scroll)->x * AS3_NN(FlxPoint *, self->scrollFactor)->x)))) + AS3_NN(FlxTilemapBuffer *, buffer)->x);
		/* copied from getScreenXY() */
		_t12 = self->_flashPoint, _t12->y = ((_t13 = self->y, (_t13 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, camera)->scroll)->y * AS3_NN(FlxPoint *, self->scrollFactor)->y)))) + AS3_NN(FlxTilemapBuffer *, buffer)->y);
		self->_flashPoint->x += (((self->_flashPoint->x > 0)) ? 0.0000001 : (-0.0000001));
		self->_flashPoint->y += (((self->_flashPoint->y > 0)) ? 0.0000001 : (-0.0000001));
		FlxTilemapBuffer_draw((FlxTilemapBuffer *)buffer, camera, self->_flashPoint);
		FlxBasic__VISIBLECOUNT++;
	}
}

/**
 * Fetches the tilemap data array.
 *
 * @param	Simple		If true, returns the data as copy, as a series of 1s and 0s (useful for auto-tiling stuff). Default value is false, meaning it will return the actual data array (NOT a copy).
 *
 * @return	An array the size of the tilemap full of integers indicating tile placement.
 */
As3List *FlxTilemap_getData(FlxTilemap *self, bool Simple)
{
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *data = NULL;
	AS3_SELF(self);
	if (!Simple) {
		return self->_data;
	}
	i = 0;
	l = AS3_NN(As3List *, self->_data)->length;
	data = List_newLength((Number)(l));
	while (i < l) {
		List_set(data, (int32_t)(i), any_num(((((int64_t)(AS3_NN(FlxTile *, (AS3_AS(any_to_inst(dyn_index_in(NULL, any_obj(self->_tileObjects), List_get(self->_data, (int32_t)(i)))), FlxTile)))->allowCollisions) > (int64_t)0)) ? 1 : 0)));
		i++;
	}
	return data;
	return NULL;
}

/**
 * Set the dirty flag on all the tilemap buffers.
 * Basically forces a reset of the drawn tilemaps, even if it wasn'tile necessary.
 *
 * @param	Dirty		Whether to flag the tilemap buffers as dirty or not.
 */
void FlxTilemap_setDirty(FlxTilemap *self, bool Dirty)
{
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	l = AS3_NN(As3List *, self->_buffers)->length;
	while (i < l) {
		AS3_NN(FlxTilemapBuffer *, (AS3_AS(any_to_inst((_t1 = self->_buffers, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxTilemapBuffer)))->dirty = Dirty;
	}
}

/**
 * Find a path through the tilemap.  Any tile with any collision flags set is treated as impassable.
 * If no path is discovered then a null reference is returned.
 *
 * @param	Start		The start point in world coordinates.
 * @param	End			The end point in world coordinates.
 * @param	Simplify	Whether to run a basic simplification algorithm over the path data, removing extra points that are on the same line.  Default value is true.
 * @param	RaySimplify	Whether to run an extra raycasting simplification algorithm over the remaining path data.  This can result in some close corners being cut, and should be used with care if at all (yet).  Default value is false.
 *
 * @return	A <code>FlxPath</code> from the start to the end.  If no path could be found, then a null reference is returned.
 */
FlxPath *FlxTilemap_findPath(FlxTilemap *self, FlxPoint *Start, FlxPoint *End, bool Simplify, bool RaySimplify)
{
	uint32_t startIndex = 0;
	uint32_t endIndex = 0;
	As3List *distances = NULL;
	As3List *points = NULL;
	FlxPoint *node = NULL;
	FlxPath *path = NULL;
	int32_t i = 0;
	Number _t1;
	Number _t2;
	As3List *_t3;
	int32_t _t4;
	AS3_SELF(self);
	/* figure out what tile we are starting and ending on. */
	startIndex = AS3_UINT((_t1 = ((Number)(AS3_INT(((Number)((AS3_NN(FlxPoint *, Start)->y - self->y)) / self->_tileHeight))) * self->widthInTiles), (_t1 + AS3_INT(((Number)((AS3_NN(FlxPoint *, Start)->x - self->x)) / self->_tileWidth)))));
	endIndex = AS3_UINT((_t2 = ((Number)(AS3_INT(((Number)((AS3_NN(FlxPoint *, End)->y - self->y)) / self->_tileHeight))) * self->widthInTiles), (_t2 + AS3_INT(((Number)((AS3_NN(FlxPoint *, End)->x - self->x)) / self->_tileWidth)))));
	/* check that the start and end are clear. */
	if ((((int64_t)(AS3_NN(FlxTile *, (AS3_AS(any_to_inst(dyn_index_in(NULL, any_obj(self->_tileObjects), List_get(self->_data, (int32_t)(startIndex)))), FlxTile)))->allowCollisions) > (int64_t)0)) || (((int64_t)(AS3_NN(FlxTile *, (AS3_AS(any_to_inst(dyn_index_in(NULL, any_obj(self->_tileObjects), List_get(self->_data, (int32_t)(endIndex)))), FlxTile)))->allowCollisions) > (int64_t)0))) {
		return NULL;
	}
	/* figure out how far each of the tiles is from the starting tile */
	distances = FlxTilemap_computePathDistance((FlxTilemap *)self, startIndex, endIndex);
	if (distances == NULL) {
		return NULL;
	}
	/* then count backward to find the shortest path. */
	points = List_new();
	FlxTilemap_walkPath((FlxTilemap *)self, distances, endIndex, points);
	/* reset the start and end points to be exact */
	node = AS3_AS(any_to_inst(List_get(points, (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, points)->length) - 1)))), FlxPoint);
	AS3_NN(FlxPoint *, node)->x = AS3_NN(FlxPoint *, Start)->x;
	AS3_NN(FlxPoint *, node)->y = AS3_NN(FlxPoint *, Start)->y;
	node = AS3_AS(any_to_inst(List_get(points, 0)), FlxPoint);
	AS3_NN(FlxPoint *, node)->x = AS3_NN(FlxPoint *, End)->x;
	AS3_NN(FlxPoint *, node)->y = AS3_NN(FlxPoint *, End)->y;
	/* some simple path cleanup options */
	if (Simplify) {
		FlxTilemap_simplifyPath((FlxTilemap *)self, points);
	}
	if (RaySimplify) {
		FlxTilemap_raySimplifyPath((FlxTilemap *)self, points);
	}
	/* finally load the remaining points into a new path object and return it */
	path = FlxPath_new(NULL);
	i = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, points)->length) - 1));
	while (i >= 0) {
		node = AS3_AS(any_to_inst((_t3 = points, _t4 = i--, List_get(_t3, _t4))), FlxPoint);
		if (node != NULL) {
			FlxPath_addPoint((FlxPath *)path, node, true);
		}
	}
	return path;
	return NULL;
}

/**
 * Pathfinding helper function, strips out extra points on the same line.
 *
 * @param	Points		An array of <code>FlxPoint</code> nodes.
 */
void FlxTilemap_simplifyPath(FlxTilemap *self, As3List *Points)
{
	Number deltaPrevious = NAN;
	Number deltaNext = NAN;
	FlxPoint *last = NULL;
	FlxPoint *node = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	AS3_SELF(self);
	last = AS3_ITEM_TO(FlxPoint *, List_get(Points, 0), List_getObj(Points, 0), &FlxPoint_class);
	i = 1;
	l = (uint32_t)(((int64_t)(AS3_NN(As3List *, Points)->length) - 1));
	while (i < l) {
		node = AS3_ITEM_TO(FlxPoint *, List_get(Points, (int32_t)(i)), List_getObj(Points, (int32_t)(i)), &FlxPoint_class);
		deltaPrevious = ((Number)((AS3_NN(FlxPoint *, node)->x - AS3_NN(FlxPoint *, last)->x)) / ((AS3_NN(FlxPoint *, node)->y - AS3_NN(FlxPoint *, last)->y)));
		deltaNext = ((Number)((AS3_NN(FlxPoint *, node)->x - any_to_num(dyn_get_site(&_dx1, NULL, List_get(Points, (int32_t)(uint32_t)(((int64_t)i + 1))), "x")))) / ((AS3_NN(FlxPoint *, node)->y - any_to_num(dyn_get_site(&_dx2, NULL, List_get(Points, (int32_t)(uint32_t)(((int64_t)i + 1))), "y")))));
		if (((any_eq(any_num(AS3_NN(FlxPoint *, last)->x), dyn_get_site(&_dx3, NULL, List_get(Points, (int32_t)(uint32_t)(((int64_t)i + 1))), "x"))) || (any_eq(any_num(AS3_NN(FlxPoint *, last)->y), dyn_get_site(&_dx4, NULL, List_get(Points, (int32_t)(uint32_t)(((int64_t)i + 1))), "y")))) || ((deltaPrevious == deltaNext))) {
			List_set(Points, (int32_t)(i), any_obj(NULL));
		} else {
			last = node;
		}
		i++;
	}
}

/**
 * Pathfinding helper function, strips out even more points by raycasting from one point to the next and dropping unnecessary points.
 *
 * @param	Points		An array of <code>FlxPoint</code> nodes.
 */
void FlxTilemap_raySimplifyPath(FlxTilemap *self, As3List *Points)
{
	FlxPoint *source = NULL;
	int32_t lastIndex = 0;
	FlxPoint *node = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	source = AS3_ITEM_TO(FlxPoint *, List_get(Points, 0), List_getObj(Points, 0), &FlxPoint_class);
	lastIndex = (-1);
	i = 1;
	l = AS3_NN(As3List *, Points)->length;
	while (i < l) {
		node = AS3_ITEM_TO(FlxPoint *, (_t1 = Points, _t2 = i++, List_get(_t1, (int32_t)(_t2))), (_t1 = Points, _t2 = i++, List_getObj(_t1, (int32_t)(_t2))), &FlxPoint_class);
		if (node == NULL) {
			continue;
		}
		if (FlxTilemap_ray((FlxTilemap *)self, source, node, self->_point, 1)) {
			if (lastIndex >= 0) {
				List_set(Points, lastIndex, any_obj(NULL));
			}
		} else {
			source = AS3_ITEM_TO(FlxPoint *, List_get(Points, lastIndex), List_getObj(Points, lastIndex), &FlxPoint_class);
		}
		lastIndex = (int32_t)(uint32_t)(((int64_t)i - 1));
	}
}

/**
 * Pathfinding helper function, floods a grid with distance information until it finds the end point.
 * NOTE: Currently this process does NOT use any kind of fancy heuristic!  It's pretty brute.
 *
 * @param	StartIndex	The starting tile's map index.
 * @param	EndIndex	The ending tile's map index.
 *
 * @return	A Flash <code>Array</code> of <code>FlxPoint</code> nodes.  If the end tile could not be found, then a null <code>Array</code> is returned instead.
 */
As3List *FlxTilemap_computePathDistance(FlxTilemap *self, uint32_t StartIndex, uint32_t EndIndex)
{
	uint32_t mapSize = 0;
	As3List *distances = NULL;
	int32_t i = 0;
	uint32_t distance = 0;
	As3List *neighbors = NULL;
	As3List *current = NULL;
	uint32_t currentIndex = 0;
	bool left = false;
	bool right = false;
	bool up = false;
	bool down = false;
	uint32_t currentLength = 0;
	bool foundEnd = false;
	uint32_t index_ = 0;
	As3List *_t1;
	int32_t _t2;
	AS3_SELF(self);
	/* Create a distance-based representation of the tilemap. */
	/* All walls are flagged as -2, all open areas as -1. */
	mapSize = AS3_UINT(((Number)self->widthInTiles * self->heightInTiles));
	distances = List_newLength((Number)(mapSize));
	i = 0;
	while ((int64_t)i < (int64_t)mapSize) {
		if (AS3_NN(FlxTile *, (AS3_AS(any_to_inst(dyn_index_in(NULL, any_obj(self->_tileObjects), List_get(self->_data, i))), FlxTile)))->allowCollisions != 0) {
			List_set(distances, i, any_num((-2)));
		} else {
			List_set(distances, i, any_num((-1)));
		}
		i++;
	}
	List_set(distances, (int32_t)(StartIndex), any_num(0));
	distance = 1;
	neighbors = LIST(any_num(StartIndex));
	foundEnd = false;
	while ((int64_t)(AS3_NN(As3List *, neighbors)->length) > (int64_t)0) {
		current = neighbors;
		neighbors = List_new();
		i = 0;
		currentLength = AS3_NN(As3List *, current)->length;
		while ((int64_t)i < (int64_t)currentLength) {
			currentIndex = AS3_UINT(any_to_num((_t1 = current, _t2 = i++, List_get(_t1, _t2))));
			if (currentIndex == EndIndex) {
				foundEnd = true;
				List_setLength(neighbors, 0, ANY_UNDEF);
				break;
			}
			/* basic map bounds */
			left = (as3_mod(currentIndex, self->widthInTiles) > 0);
			right = (as3_mod(currentIndex, self->widthInTiles) < ((int64_t)self->widthInTiles - 1));
			up = (((Number)currentIndex / self->widthInTiles) > 0);
			down = (((Number)currentIndex / self->widthInTiles) < ((int64_t)self->heightInTiles - 1));
			if (up) {
				index_ = (uint32_t)(((int64_t)currentIndex - self->widthInTiles));
				if (any_eq(List_get(distances, (int32_t)(index_)), any_num((-1)))) {
					List_set(distances, (int32_t)(index_), any_num(distance));
					List_push(AS3_NN(As3List *, neighbors), any_num(index_));
				}
			}
			if (right) {
				index_ = (uint32_t)(((int64_t)currentIndex + 1));
				if (any_eq(List_get(distances, (int32_t)(index_)), any_num((-1)))) {
					List_set(distances, (int32_t)(index_), any_num(distance));
					List_push(AS3_NN(As3List *, neighbors), any_num(index_));
				}
			}
			if (down) {
				index_ = (uint32_t)(((int64_t)currentIndex + self->widthInTiles));
				if (any_eq(List_get(distances, (int32_t)(index_)), any_num((-1)))) {
					List_set(distances, (int32_t)(index_), any_num(distance));
					List_push(AS3_NN(As3List *, neighbors), any_num(index_));
				}
			}
			if (left) {
				index_ = (uint32_t)(((int64_t)currentIndex - 1));
				if (any_eq(List_get(distances, (int32_t)(index_)), any_num((-1)))) {
					List_set(distances, (int32_t)(index_), any_num(distance));
					List_push(AS3_NN(As3List *, neighbors), any_num(index_));
				}
			}
			if (up && right) {
				index_ = (uint32_t)(((int64_t)((int64_t)currentIndex - self->widthInTiles) + 1));
				if (((any_eq(List_get(distances, (int32_t)(index_)), any_num((-1)))) && ((any_to_num(List_get(distances, (int32_t)(uint32_t)(((int64_t)currentIndex - self->widthInTiles)))) >= (-1)))) && ((any_to_num(List_get(distances, (int32_t)(uint32_t)(((int64_t)currentIndex + 1)))) >= (-1)))) {
					List_set(distances, (int32_t)(index_), any_num(distance));
					List_push(AS3_NN(As3List *, neighbors), any_num(index_));
				}
			}
			if (right && down) {
				index_ = (uint32_t)(((int64_t)((int64_t)currentIndex + self->widthInTiles) + 1));
				if (((any_eq(List_get(distances, (int32_t)(index_)), any_num((-1)))) && ((any_to_num(List_get(distances, (int32_t)(uint32_t)(((int64_t)currentIndex + self->widthInTiles)))) >= (-1)))) && ((any_to_num(List_get(distances, (int32_t)(uint32_t)(((int64_t)currentIndex + 1)))) >= (-1)))) {
					List_set(distances, (int32_t)(index_), any_num(distance));
					List_push(AS3_NN(As3List *, neighbors), any_num(index_));
				}
			}
			if (left && down) {
				index_ = (uint32_t)(((int64_t)((int64_t)currentIndex + self->widthInTiles) - 1));
				if (((any_eq(List_get(distances, (int32_t)(index_)), any_num((-1)))) && ((any_to_num(List_get(distances, (int32_t)(uint32_t)(((int64_t)currentIndex + self->widthInTiles)))) >= (-1)))) && ((any_to_num(List_get(distances, (int32_t)(uint32_t)(((int64_t)currentIndex - 1)))) >= (-1)))) {
					List_set(distances, (int32_t)(index_), any_num(distance));
					List_push(AS3_NN(As3List *, neighbors), any_num(index_));
				}
			}
			if (up && left) {
				index_ = (uint32_t)(((int64_t)((int64_t)currentIndex - self->widthInTiles) - 1));
				if (((any_eq(List_get(distances, (int32_t)(index_)), any_num((-1)))) && ((any_to_num(List_get(distances, (int32_t)(uint32_t)(((int64_t)currentIndex - self->widthInTiles)))) >= (-1)))) && ((any_to_num(List_get(distances, (int32_t)(uint32_t)(((int64_t)currentIndex - 1)))) >= (-1)))) {
					List_set(distances, (int32_t)(index_), any_num(distance));
					List_push(AS3_NN(As3List *, neighbors), any_num(index_));
				}
			}
		}
		distance++;
	}
	if (!foundEnd) {
		distances = NULL;
	}
	return distances;
	return NULL;
}

/**
 * Pathfinding helper function, recursively walks the grid and finds a shortest path back to the start.
 *
 * @param	Data	A Flash <code>Array</code> of distance information.
 * @param	Start	The tile we're on in our walk backward.
 * @param	Points	A Flash <code>Array</code> of <code>FlxPoint</code> nodes composing the path from the start to the end, compiled in reverse order.
 */
void FlxTilemap_walkPath(FlxTilemap *self, As3List *Data, uint32_t Start, As3List *Points)
{
	bool left = false;
	bool right = false;
	bool up = false;
	bool down = false;
	uint32_t current = 0;
	uint32_t i = 0;
	Number _t1;
	Number _t2;
	Number _t3;
	AS3_SELF(self);
	List_push(AS3_NN(As3List *, Points), any_obj((_t2 = ((_t1 = self->x, (_t1 + ((Number)(AS3_UINT(as3_mod(Start, self->widthInTiles))) * self->_tileWidth))) + (self->_tileWidth * 0.5)), FlxPoint_new(_t2, ((_t3 = self->y, (_t3 + ((Number)(AS3_UINT(((Number)Start / self->widthInTiles))) * self->_tileHeight))) + (self->_tileHeight * 0.5))))));
	if (any_eq(List_get(Data, (int32_t)(Start)), any_num(0))) {
		return;
	}
	/* basic map bounds */
	left = (as3_mod(Start, self->widthInTiles) > 0);
	right = (as3_mod(Start, self->widthInTiles) < ((int64_t)self->widthInTiles - 1));
	up = (((Number)Start / self->widthInTiles) > 0);
	down = (((Number)Start / self->widthInTiles) < ((int64_t)self->heightInTiles - 1));
	current = AS3_UINT(any_to_num(List_get(Data, (int32_t)(Start))));
	if (up) {
		i = (uint32_t)(((int64_t)Start - self->widthInTiles));
		if (((any_to_num(List_get(Data, (int32_t)(i))) >= 0)) && ((any_to_num(List_get(Data, (int32_t)(i))) < current))) {
			FlxTilemap_walkPath((FlxTilemap *)self, Data, i, Points);
			return;
		}
	}
	if (right) {
		i = (uint32_t)(((int64_t)Start + 1));
		if (((any_to_num(List_get(Data, (int32_t)(i))) >= 0)) && ((any_to_num(List_get(Data, (int32_t)(i))) < current))) {
			FlxTilemap_walkPath((FlxTilemap *)self, Data, i, Points);
			return;
		}
	}
	if (down) {
		i = (uint32_t)(((int64_t)Start + self->widthInTiles));
		if (((any_to_num(List_get(Data, (int32_t)(i))) >= 0)) && ((any_to_num(List_get(Data, (int32_t)(i))) < current))) {
			FlxTilemap_walkPath((FlxTilemap *)self, Data, i, Points);
			return;
		}
	}
	if (left) {
		i = (uint32_t)(((int64_t)Start - 1));
		if (((any_to_num(List_get(Data, (int32_t)(i))) >= 0)) && ((any_to_num(List_get(Data, (int32_t)(i))) < current))) {
			FlxTilemap_walkPath((FlxTilemap *)self, Data, i, Points);
			return;
		}
	}
	if (up && right) {
		i = (uint32_t)(((int64_t)((int64_t)Start - self->widthInTiles) + 1));
		if (((any_to_num(List_get(Data, (int32_t)(i))) >= 0)) && ((any_to_num(List_get(Data, (int32_t)(i))) < current))) {
			FlxTilemap_walkPath((FlxTilemap *)self, Data, i, Points);
			return;
		}
	}
	if (right && down) {
		i = (uint32_t)(((int64_t)((int64_t)Start + self->widthInTiles) + 1));
		if (((any_to_num(List_get(Data, (int32_t)(i))) >= 0)) && ((any_to_num(List_get(Data, (int32_t)(i))) < current))) {
			FlxTilemap_walkPath((FlxTilemap *)self, Data, i, Points);
			return;
		}
	}
	if (left && down) {
		i = (uint32_t)(((int64_t)((int64_t)Start + self->widthInTiles) - 1));
		if (((any_to_num(List_get(Data, (int32_t)(i))) >= 0)) && ((any_to_num(List_get(Data, (int32_t)(i))) < current))) {
			FlxTilemap_walkPath((FlxTilemap *)self, Data, i, Points);
			return;
		}
	}
	if (up && left) {
		i = (uint32_t)(((int64_t)((int64_t)Start - self->widthInTiles) - 1));
		if (((any_to_num(List_get(Data, (int32_t)(i))) >= 0)) && ((any_to_num(List_get(Data, (int32_t)(i))) < current))) {
			FlxTilemap_walkPath((FlxTilemap *)self, Data, i, Points);
			return;
		}
	}
}

/**
 * Checks to see if some <code>FlxObject</code> overlaps this <code>FlxObject</code> object in world space.
 * If the group has a LOT of things in it, it might be faster to use <code>FlxG.overlaps()</code>.
 * WARNING: Currently tilemaps do NOT support screen space overlap checks!
 *
 * @param	Object			The object being tested.
 * @param	InScreenSpace	Whether to take scroll factors into account when checking for overlap.
 * @param	Camera			Specify which game camera you want.  If null getScreenXY() will just grab the first global camera.
 *
 * @return	Whether or not the two objects overlap.
 */
bool FlxTilemap_overlaps(FlxTilemap *self, FlxBasic *ObjectOrGroup, bool InScreenSpace, FlxCamera *Camera)
{
	bool results = false;
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *members = NULL;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if (as3_is((void *)ObjectOrGroup, &FlxGroup_class)) {
		results = false;
		i = 0;
		members = AS3_NN(FlxGroup *, (AS3_AS((void *)ObjectOrGroup, FlxGroup)))->members;
		while ((int64_t)i < (int64_t)0) {
			basic = AS3_AS(any_to_inst((_t1 = members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
			if (as3_is((void *)basic, &FlxObject_class)) {
				if (FlxTilemap_overlapsWithCallback((FlxTilemap *)self, AS3_AS((void *)basic, FlxObject), any_obj(NULL), false, NULL)) {
					results = true;
				}
			} else {
				if (V_FlxObject_overlaps(self, basic, InScreenSpace, Camera)) {
					results = true;
				}
			}
		}
		return results;
	} else if (as3_is((void *)ObjectOrGroup, &FlxObject_class)) {
		return FlxTilemap_overlapsWithCallback((FlxTilemap *)self, AS3_AS((void *)ObjectOrGroup, FlxObject), any_obj(NULL), false, NULL);
	}
	return false;
	return false;
}

/**
 * Checks to see if this <code>FlxObject</code> were located at the given position, would it overlap the <code>FlxObject</code> or <code>FlxGroup</code>?
 * This is distinct from overlapsPoint(), which just checks that point, rather than taking the object's size into account.
 * WARNING: Currently tilemaps do NOT support screen space overlap checks!
 *
 * @param	X				The X position you want to check.  Pretends this object (the caller, not the parameter) is located here.
 * @param	Y				The Y position you want to check.  Pretends this object (the caller, not the parameter) is located here.
 * @param	ObjectOrGroup	The object or group being tested.
 * @param	InScreenSpace	Whether to take scroll factors into account when checking for overlap.  Default is false, or "only compare in world space."
 * @param	Camera			Specify which game camera you want.  If null getScreenXY() will just grab the first global camera.
 *
 * @return	Whether or not the two objects overlap.
 */
bool FlxTilemap_overlapsAt(FlxTilemap *self, Number X, Number Y, FlxBasic *ObjectOrGroup, bool InScreenSpace, FlxCamera *Camera)
{
	bool results = false;
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *members = NULL;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if (as3_is((void *)ObjectOrGroup, &FlxGroup_class)) {
		results = false;
		i = 0;
		members = AS3_NN(FlxGroup *, (AS3_AS((void *)ObjectOrGroup, FlxGroup)))->members;
		while ((int64_t)i < (int64_t)0) {
			basic = AS3_AS(any_to_inst((_t1 = members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
			if (as3_is((void *)basic, &FlxObject_class)) {
				AS3_NN(FlxPoint *, self->_point)->x = X;
				AS3_NN(FlxPoint *, self->_point)->y = Y;
				if (FlxTilemap_overlapsWithCallback((FlxTilemap *)self, AS3_AS((void *)basic, FlxObject), any_obj(NULL), false, self->_point)) {
					results = true;
				}
			} else {
				if (V_FlxObject_overlapsAt(self, X, Y, basic, InScreenSpace, Camera)) {
					results = true;
				}
			}
		}
		return results;
	} else if (as3_is((void *)ObjectOrGroup, &FlxObject_class)) {
		AS3_NN(FlxPoint *, self->_point)->x = X;
		AS3_NN(FlxPoint *, self->_point)->y = Y;
		return FlxTilemap_overlapsWithCallback((FlxTilemap *)self, AS3_AS((void *)ObjectOrGroup, FlxObject), any_obj(NULL), false, self->_point);
	}
	return false;
	return false;
}

/**
 * Checks if the Object overlaps any tiles with any collision flags set,
 * and calls the specified callback function (if there is one).
 * Also calls the tile's registered callback if the filter matches.
 *
 * @param	Object				The <code>FlxObject</code> you are checking for overlaps against.
 * @param	Callback			An optional function that takes the form "myCallback(Object1:FlxObject,Object2:FlxObject)", where Object1 is a FlxTile object, and Object2 is the object passed in in the first parameter of this method.
 * @param	FlipCallbackParams	Used to preserve A-B list ordering from FlxObject.separate() - returns the FlxTile object as the second parameter instead.
 * @param	Position			Optional, specify a custom position for the tilemap (useful for overlapsAt()-type funcitonality).
 *
 * @return	Whether there were overlaps, or if a callback was specified, whatever the return value of the callback was.
 */
bool FlxTilemap_overlapsWithCallback(FlxTilemap *self, FlxObject *Object, Any Callback, bool FlipCallbackParams, FlxPoint *Position)
{
	bool results = false;
	Number X = NAN;
	Number Y = NAN;
	int32_t selectionX = 0;
	int32_t selectionY = 0;
	uint32_t selectionWidth = 0;
	uint32_t selectionHeight = 0;
	uint32_t rowStart = 0;
	uint32_t row = 0;
	uint32_t column = 0;
	FlxTile *tile = NULL;
	bool overlapFound = false;
	Number deltaX = NAN;
	Number deltaY = NAN;
	int32_t _t1;
	int32_t _t2;
	AS3_SELF(self);
	results = false;
	X = self->x;
	Y = self->y;
	if (Position != NULL) {
		X = AS3_NN(FlxPoint *, Position)->x;
		Y = AS3_NN(FlxPoint *, Position)->y;
	}
	/* Figure out what tiles we need to check against */
	selectionX = AS3_INT(FlxU_floor(((Number)((AS3_NN(FlxObject *, Object)->x - X)) / self->_tileWidth)));
	selectionY = AS3_INT(FlxU_floor(((Number)((AS3_NN(FlxObject *, Object)->y - Y)) / self->_tileHeight)));
	selectionWidth = AS3_UINT(((_t1 = selectionX, (_t1 + (FlxU_ceil(((Number)(AS3_NN(FlxObject *, Object)->width) / self->_tileWidth))))) + 1));
	selectionHeight = AS3_UINT(((_t2 = selectionY, (_t2 + FlxU_ceil(((Number)(AS3_NN(FlxObject *, Object)->height) / self->_tileHeight)))) + 1));
	/* Then bound these coordinates by the map edges */
	if (selectionX < 0) {
		selectionX = 0;
	}
	if (selectionY < 0) {
		selectionY = 0;
	}
	if (selectionWidth > self->widthInTiles) {
		selectionWidth = self->widthInTiles;
	}
	if (selectionHeight > self->heightInTiles) {
		selectionHeight = self->heightInTiles;
	}
	/* Then loop through this selection of tiles and call FlxObject.separate() accordingly */
	rowStart = AS3_UINT(((Number)selectionY * self->widthInTiles));
	row = AS3_UINT(selectionY);
	deltaX = (X - AS3_NN(FlxPoint *, self->last)->x);
	deltaY = (Y - AS3_NN(FlxPoint *, self->last)->y);
	while (row < selectionHeight) {
		column = AS3_UINT(selectionX);
		while (column < selectionWidth) {
			overlapFound = false;
			tile = AS3_AS(any_to_inst(dyn_index_in(NULL, any_obj(self->_tileObjects), List_get(self->_data, (int32_t)(uint32_t)(((int64_t)rowStart + column))))), FlxTile);
			if (AS3_NN(FlxTile *, tile)->allowCollisions != 0) {
				AS3_NN(FlxTile *, tile)->x = (X + ((Number)column * self->_tileWidth));
				AS3_NN(FlxTile *, tile)->y = (Y + ((Number)row * self->_tileHeight));
				AS3_NN(FlxPoint *, AS3_NN(FlxTile *, tile)->last)->x = (AS3_NN(FlxTile *, tile)->x - deltaX);
				AS3_NN(FlxPoint *, AS3_NN(FlxTile *, tile)->last)->y = (AS3_NN(FlxTile *, tile)->y - deltaY);
				if (!any_is_null(Callback)) {
					if (FlipCallbackParams) {
						overlapFound = any_to_bool(any_callv(Callback, 2, (Any[]){any_obj(Object), any_obj(tile)}));
					} else {
						overlapFound = any_to_bool(any_callv(Callback, 2, (Any[]){any_obj(tile), any_obj(Object)}));
					}
				} else {
					overlapFound = ((((((AS3_NN(FlxObject *, Object)->x + AS3_NN(FlxObject *, Object)->width) > AS3_NN(FlxTile *, tile)->x)) && ((AS3_NN(FlxObject *, Object)->x < (AS3_NN(FlxTile *, tile)->x + AS3_NN(FlxTile *, tile)->width)))) && (((AS3_NN(FlxObject *, Object)->y + AS3_NN(FlxObject *, Object)->height) > AS3_NN(FlxTile *, tile)->y))) && ((AS3_NN(FlxObject *, Object)->y < (AS3_NN(FlxTile *, tile)->y + AS3_NN(FlxTile *, tile)->height))));
				}
				if (overlapFound) {
					if ((!any_is_null(AS3_NN(FlxTile *, tile)->callback)) && ((((AS3_NN(FlxTile *, tile)->filter == NULL)) || (as3_is_value(any_obj(Object), any_classref(AS3_NN(FlxTile *, tile)->filter)))))) {
						AS3_NN(FlxTile *, tile)->mapIndex = (uint32_t)(((int64_t)rowStart + column));
						any_callv(AS3_NN(FlxTile *, tile)->callback, 2, (Any[]){any_obj(tile), any_obj(Object)});
					}
					results = true;
				}
			} else if ((!any_is_null(AS3_NN(FlxTile *, tile)->callback)) && ((((AS3_NN(FlxTile *, tile)->filter == NULL)) || (as3_is_value(any_obj(Object), any_classref(AS3_NN(FlxTile *, tile)->filter)))))) {
				AS3_NN(FlxTile *, tile)->mapIndex = (uint32_t)(((int64_t)rowStart + column));
				any_callv(AS3_NN(FlxTile *, tile)->callback, 2, (Any[]){any_obj(tile), any_obj(Object)});
			}
			column++;
		}
		rowStart = (uint32_t)(((int64_t)rowStart + self->widthInTiles));
		row++;
	}
	return results;
	return false;
}

/**
 * Checks to see if a point in 2D world space overlaps this <code>FlxObject</code> object.
 *
 * @param	Point			The point in world space you want to check.
 * @param	InScreenSpace	Whether to take scroll factors into account when checking for overlap.
 * @param	Camera			Specify which game camera you want.  If null getScreenXY() will just grab the first global camera.
 *
 * @return	Whether or not the point overlaps this object.
 */
bool FlxTilemap_overlapsPoint(FlxTilemap *self, FlxPoint *Point, bool InScreenSpace, FlxCamera *Camera)
{
	As3List *_t1;
	As3List *_t2;
	uint32_t _t3;
	Any _t4;
	As3List *_t5;
	As3List *_t6;
	uint32_t _t7;
	Any _t8;
	AS3_SELF(self);
	if (!InScreenSpace) {
		return ((int64_t)(AS3_NN(FlxTile *, (AS3_AS(any_to_inst((_t1 = self->_tileObjects, _t4 = (_t2 = self->_data, _t3 = AS3_UINT((((Number)(AS3_UINT(((Number)((AS3_NN(FlxPoint *, Point)->y - self->y)) / self->_tileHeight))) * self->widthInTiles) + ((Number)((AS3_NN(FlxPoint *, Point)->x - self->x)) / self->_tileWidth))), List_get(_t2, (int32_t)(_t3))), dyn_index_in(NULL, any_obj(_t1), _t4))), FlxTile)))->allowCollisions) > (int64_t)0);
	}
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	AS3_NN(FlxPoint *, Point)->x = (AS3_NN(FlxPoint *, Point)->x - AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->x);
	AS3_NN(FlxPoint *, Point)->y = (AS3_NN(FlxPoint *, Point)->y - AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->y);
	FlxObject_getScreenXY((FlxObject *)self, self->_point, Camera);
	return ((int64_t)(AS3_NN(FlxTile *, (AS3_AS(any_to_inst((_t5 = self->_tileObjects, _t8 = (_t6 = self->_data, _t7 = AS3_UINT((((Number)(AS3_UINT(((Number)((AS3_NN(FlxPoint *, Point)->y - AS3_NN(FlxPoint *, self->_point)->y)) / self->_tileHeight))) * self->widthInTiles) + ((Number)((AS3_NN(FlxPoint *, Point)->x - AS3_NN(FlxPoint *, self->_point)->x)) / self->_tileWidth))), List_get(_t6, (int32_t)(_t7))), dyn_index_in(NULL, any_obj(_t5), _t8))), FlxTile)))->allowCollisions) > (int64_t)0);
	return false;
}

/**
 * Check the value of a particular tile.
 *
 * @param	X		The X coordinate of the tile (in tiles, not pixels).
 * @param	Y		The Y coordinate of the tile (in tiles, not pixels).
 *
 * @return	A uint containing the value of the tile at this spot in the array.
 */
uint32_t FlxTilemap_getTile(FlxTilemap *self, uint32_t X, uint32_t Y)
{
	AS3_SELF(self);
	return AS3_UINT(any_to_num(any_as_prim(List_get(self->_data, AS3_INT((((Number)Y * self->widthInTiles) + X))), 'u')));
	return 0;
}

/**
 * Get the value of a tile in the tilemap by index.
 *
 * @param	Index	The slot in the data array (Y * widthInTiles + X) where this tile is stored.
 *
 * @return	A uint containing the value of the tile at this spot in the array.
 */
uint32_t FlxTilemap_getTileByIndex(FlxTilemap *self, uint32_t Index)
{
	AS3_SELF(self);
	return AS3_UINT(any_to_num(any_as_prim(List_get(self->_data, (int32_t)(Index)), 'u')));
	return 0;
}

/**
 * Returns a new Flash <code>Array</code> full of every map index of the requested tile type.
 *
 * @param	Index	The requested tile type.
 *
 * @return	An <code>Array</code> with a list of all map indices of that tile type.
 */
As3List *FlxTilemap_getTileInstances(FlxTilemap *self, uint32_t Index)
{
	As3List *array = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	AS3_SELF(self);
	array = NULL;
	i = 0;
	l = AS3_UINT(((Number)self->widthInTiles * self->heightInTiles));
	while (i < l) {
		if (any_eq(List_get(self->_data, (int32_t)(i)), any_num(Index))) {
			if (array == NULL) {
				array = List_new();
			}
			List_push(AS3_NN(As3List *, array), any_num(i));
		}
		i++;
	}
	return array;
	return NULL;
}

/**
 * Returns a new Flash <code>Array</code> full of every coordinate of the requested tile type.
 *
 * @param	Index		The requested tile type.
 * @param	Midpoint	Whether to return the coordinates of the tile midpoint, or upper left corner. Default is true, return midpoint.
 *
 * @return	An <code>Array</code> with a list of all the coordinates of that tile type.
 */
As3List *FlxTilemap_getTileCoords(FlxTilemap *self, uint32_t Index, bool Midpoint)
{
	As3List *array = NULL;
	FlxPoint *point = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	Number _t1;
	Number _t2;
	Number _t3;
	AS3_SELF(self);
	array = NULL;
	i = 0;
	l = AS3_UINT(((Number)self->widthInTiles * self->heightInTiles));
	while (i < l) {
		if (any_eq(List_get(self->_data, (int32_t)(i)), any_num(Index))) {
			point = (_t2 = (_t1 = self->x, (_t1 + ((Number)(AS3_UINT(as3_mod(i, self->widthInTiles))) * self->_tileWidth))), FlxPoint_new(_t2, (_t3 = self->y, (_t3 + ((Number)(AS3_UINT(((Number)i / self->widthInTiles))) * self->_tileHeight)))));
			if (Midpoint) {
				AS3_NN(FlxPoint *, point)->x += (self->_tileWidth * 0.5);
				AS3_NN(FlxPoint *, point)->y += (self->_tileHeight * 0.5);
			}
			if (array == NULL) {
				array = List_new();
			}
			List_push(AS3_NN(As3List *, array), any_obj(point));
		}
		i++;
	}
	return array;
	return NULL;
}

/**
 * Change the data and graphic of a tile in the tilemap.
 *
 * @param	X				The X coordinate of the tile (in tiles, not pixels).
 * @param	Y				The Y coordinate of the tile (in tiles, not pixels).
 * @param	Tile			The new integer data you wish to inject.
 * @param	UpdateGraphics	Whether the graphical representation of this tile should change.
 *
 * @return	Whether or not the tile was actually changed.
 */
bool FlxTilemap_setTile(FlxTilemap *self, uint32_t X, uint32_t Y, uint32_t Tile, bool UpdateGraphics)
{
	AS3_SELF(self);
	if (((X >= self->widthInTiles)) || ((Y >= self->heightInTiles))) {
		return false;
	}
	return FlxTilemap_setTileByIndex((FlxTilemap *)self, AS3_UINT((((Number)Y * self->widthInTiles) + X)), Tile, UpdateGraphics);
	return false;
}

/**
 * Change the data and graphic of a tile in the tilemap.
 *
 * @param	Index			The slot in the data array (Y * widthInTiles + X) where this tile is stored.
 * @param	Tile			The new integer data you wish to inject.
 * @param	UpdateGraphics	Whether the graphical representation of this tile should change.
 *
 * @return	Whether or not the tile was actually changed.
 */
bool FlxTilemap_setTileByIndex(FlxTilemap *self, uint32_t Index, uint32_t Tile, bool UpdateGraphics)
{
	bool ok = false;
	uint32_t i = 0;
	int32_t row = 0;
	int32_t rowLength = 0;
	int32_t column = 0;
	int32_t columnHeight = 0;
	AS3_SELF(self);
	if (Index >= AS3_NN(As3List *, self->_data)->length) {
		return false;
	}
	ok = true;
	List_set(self->_data, (int32_t)(Index), any_num(Tile));
	if (!UpdateGraphics) {
		return ok;
	}
	FlxTilemap_setDirty((FlxTilemap *)self, true);
	if (self->auto_ == FlxTilemap_OFF) {
		FlxTilemap_updateTile((FlxTilemap *)self, Index);
		return ok;
	}
	/* If this map is autotiled and it changes, locally update the arrangement */
	row = (int32_t)(uint32_t)(((int64_t)(AS3_INT(((Number)Index / self->widthInTiles))) - 1));
	rowLength = (int32_t)(uint32_t)(((int64_t)row + 3));
	column = AS3_INT((as3_mod(Index, self->widthInTiles) - 1));
	columnHeight = (int32_t)(uint32_t)(((int64_t)column + 3));
	while (row < rowLength) {
		column = (int32_t)(uint32_t)(((int64_t)columnHeight - 3));
		while (column < columnHeight) {
			if (((((row >= 0)) && (((int64_t)row < (int64_t)self->heightInTiles))) && ((column >= 0))) && (((int64_t)column < (int64_t)self->widthInTiles))) {
				i = AS3_UINT((((Number)row * self->widthInTiles) + column));
				FlxTilemap_autoTile((FlxTilemap *)self, i);
				FlxTilemap_updateTile((FlxTilemap *)self, i);
			}
			column++;
		}
		row++;
	}
	return ok;
	return false;
}

/**
 * Adjust collision settings and/or bind a callback function to a range of tiles.
 * This callback function, if present, is triggered by calls to overlap() or overlapsWithCallback().
 *
 * @param	Tile			The tile or tiles you want to adjust.
 * @param	AllowCollisions	Modify the tile or tiles to only allow collisions from certain directions, use FlxObject constants NONE, ANY, LEFT, RIGHT, etc.  Default is "ANY".
 * @param	Callback		The function to trigger, e.g. <code>lavaCallback(Tile:FlxTile, Object:FlxObject)</code>.
 * @param	CallbackFilter	If you only want the callback to go off for certain classes or objects based on a certain class, set that class here.
 * @param	Range			If you want this callback to work for a bunch of different tiles, input the range here.  Default value is 1.
 */
void FlxTilemap_setTileProperties(FlxTilemap *self, uint32_t Tile, uint32_t AllowCollisions, Any Callback, const void *CallbackFilter, uint32_t Range)
{
	FlxTile *tile = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if ((int64_t)Range <= (int64_t)0) {
		Range = 1;
	}
	i = Tile;
	l = (uint32_t)(((int64_t)Tile + Range));
	while (i < l) {
		tile = AS3_AS(any_to_inst((_t1 = self->_tileObjects, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxTile);
		AS3_NN(FlxTile *, tile)->allowCollisions = AllowCollisions;
		AS3_STORE_WB_ANY(AS3_NN(FlxTile *, tile)->callback, Callback);
		AS3_STORE_FIELD(const void *, AS3_NN(FlxTile *, tile), AS3_NN(FlxTile *, tile)->filter, CallbackFilter);
	}
}

/**
 * Call this function to lock the automatic camera to the map's edges.
 *
 * @param	Camera			Specify which game camera you want.  If null getScreenXY() will just grab the first global camera.
 * @param	Border			Adjusts the camera follow boundary by whatever number of tiles you specify here.  Handy for blocking off deadends that are offscreen, etc.  Use a negative number to add padding instead of hiding the edges.
 * @param	UpdateWorld		Whether to update the collision system's world size, default value is true.
 */
void FlxTilemap_follow(FlxTilemap *self, FlxCamera *Camera, int32_t Border, bool UpdateWorld)
{
	AS3_SELF(self);
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	FlxCamera_setBounds((FlxCamera *)Camera, (self->x + ((Number)Border * self->_tileWidth)), (self->y + ((Number)Border * self->_tileHeight)), (self->width - (((Number)Border * self->_tileWidth) * 2)), (self->height - (((Number)Border * self->_tileHeight) * 2)), UpdateWorld);
}

/**
 * Get the world coordinates and size of the entire tilemap as a <code>FlxRect</code>.
 *
 * @param	Bounds		Optional, pass in a pre-existing <code>FlxRect</code> to prevent instantiation of a new object.
 *
 * @return	A <code>FlxRect</code> containing the world coordinates and size of the entire tilemap.
 */
FlxRect *FlxTilemap_getBounds(FlxTilemap *self, FlxRect *Bounds)
{
	AS3_SELF(self);
	if (Bounds == NULL) {
		Bounds = FlxRect_new(0, 0, 0, 0);
	}
	return FlxRect_make((FlxRect *)Bounds, self->x, self->y, self->width, self->height);
	return NULL;
}

/**
 * Shoots a ray from the start point to the end point.
 * If/when it passes through a tile, it stores that point and returns false.
 *
 * @param	Start		The world coordinates of the start of the ray.
 * @param	End			The world coordinates of the end of the ray.
 * @param	Result		A <code>Point</code> object containing the first wall impact.
 * @param	Resolution	Defaults to 1, meaning check every tile or so.  Higher means more checks!
 * @return	Returns true if the ray made it from Start to End without hitting anything.  Returns false and fills Result if a tile was hit.
 */
bool FlxTilemap_ray(FlxTilemap *self, FlxPoint *Start, FlxPoint *End, FlxPoint *Result, Number Resolution)
{
	Number step = NAN;
	Number deltaX = NAN;
	Number deltaY = NAN;
	Number distance = NAN;
	uint32_t steps = 0;
	Number stepX = NAN;
	Number stepY = NAN;
	Number curX = NAN;
	Number curY = NAN;
	uint32_t tileX = 0;
	uint32_t tileY = 0;
	uint32_t i = 0;
	Number rx = NAN;
	Number ry = NAN;
	Number q = NAN;
	Number lx = NAN;
	Number ly = NAN;
	AS3_SELF(self);
	step = (Number)(self->_tileWidth);
	if (self->_tileHeight < self->_tileWidth) {
		step = (Number)(self->_tileHeight);
	}
	step /= Resolution;
	deltaX = (AS3_NN(FlxPoint *, End)->x - AS3_NN(FlxPoint *, Start)->x);
	deltaY = (AS3_NN(FlxPoint *, End)->y - AS3_NN(FlxPoint *, Start)->y);
	distance = Math_sqrt(((deltaX * deltaX) + (deltaY * deltaY)));
	steps = AS3_UINT(ceil(((Number)distance / step)));
	stepX = ((Number)deltaX / steps);
	stepY = ((Number)deltaY / steps);
	curX = ((AS3_NN(FlxPoint *, Start)->x - stepX) - self->x);
	curY = ((AS3_NN(FlxPoint *, Start)->y - stepY) - self->y);
	i = 0;
	while (i < steps) {
		curX += stepX;
		curY += stepY;
		if (((((curX < 0)) || ((curX > self->width))) || ((curY < 0))) || ((curY > self->height))) {
			i++;
			continue;
		}
		tileX = AS3_UINT(((Number)curX / self->_tileWidth));
		tileY = AS3_UINT(((Number)curY / self->_tileHeight));
		if (AS3_NN(FlxTile *, (AS3_AS(any_to_inst(dyn_index_in(NULL, any_obj(self->_tileObjects), List_get(self->_data, AS3_INT((((Number)tileY * self->widthInTiles) + tileX))))), FlxTile)))->allowCollisions != 0) {
			/* Some basic helper stuff */
			tileX = AS3_UINT(((Number)tileX * self->_tileWidth));
			tileY = AS3_UINT(((Number)tileY * self->_tileHeight));
			rx = 0;
			ry = 0;
			lx = (curX - stepX);
			ly = (curY - stepY);
			/* Figure out if it crosses the X boundary */
			q = (Number)(tileX);
			if (deltaX < 0) {
				q += self->_tileWidth;
			}
			rx = q;
			ry = (ly + (stepY * (((Number)((q - lx)) / stepX))));
			if (((ry > tileY)) && ((ry < ((int64_t)tileY + self->_tileHeight)))) {
				if (Result == NULL) {
					Result = FlxPoint_new(0, 0);
				}
				AS3_NN(FlxPoint *, Result)->x = rx;
				AS3_NN(FlxPoint *, Result)->y = ry;
				return false;
			}
			/* Else, figure out if it crosses the Y boundary */
			q = (Number)(tileY);
			if (deltaY < 0) {
				q += self->_tileHeight;
			}
			rx = (lx + (stepX * (((Number)((q - ly)) / stepY))));
			ry = q;
			if (((rx > tileX)) && ((rx < ((int64_t)tileX + self->_tileWidth)))) {
				if (Result == NULL) {
					Result = FlxPoint_new(0, 0);
				}
				AS3_NN(FlxPoint *, Result)->x = rx;
				AS3_NN(FlxPoint *, Result)->y = ry;
				return false;
			}
			return true;
		}
		i++;
	}
	return true;
	return false;
}

/**
 * Converts a one-dimensional array of tile data to a comma-separated string.
 *
 * @param	Data		An array full of integer tile references.
 * @param	Width		The number of tiles in each row.
 * @param	Invert		Recommended only for 1-bit arrays - changes 0s to 1s and vice versa.
 *
 * @return	A comma-separated string containing the level data in a <code>FlxTilemap</code>-friendly format.
 */
const char *FlxTilemap_arrayToCSV(As3List *Data, int32_t Width, bool Invert)
{
	uint32_t row = 0;
	uint32_t column = 0;
	const char *csv = NULL;
	int32_t Height = 0;
	int32_t index_ = 0;
	As3StrOwn csv_own = {0};
	row = 0;
	Height = AS3_INT(((Number)(AS3_NN(As3List *, Data)->length) / Width));
	while ((int64_t)row < (int64_t)Height) {
		column = 0;
		while ((int64_t)column < (int64_t)Width) {
			index_ = AS3_INT(any_to_num(List_get(Data, AS3_INT((((Number)row * Width) + column)))));
			if (Invert) {
				if (index_ == 0) {
					index_ = 1;
				} else if (index_ == 1) {
					index_ = 0;
				}
			}
			if ((int64_t)column == (int64_t)0) {
				if ((int64_t)row == (int64_t)0) {
					csv = AS3_CAT_OWN(&csv_own, as3_str_or_empty(csv), as3_num_str(index_));
				} else {
					csv = AS3_CAT_OWN(&csv_own, csv, AS3_CAT("\n", as3_num_str(index_)));
				}
			} else {
				csv = AS3_CAT_OWN(&csv_own, csv, AS3_CAT(", ", as3_num_str(index_)));
			}
			column++;
		}
		row++;
	}
	return csv;
	return NULL;
}

/**
 * Converts a <code>BitmapData</code> object to a comma-separated string.
 * Black pixels are flagged as 'solid' by default,
 * non-black pixels are set as non-colliding.
 * Black pixels must be PURE BLACK.
 *
 * @param	bitmapData	A Flash <code>BitmapData</code> object, preferably black and white.
 * @param	Invert		Load white pixels as solid instead.
 * @param	Scale		Default is 1.  Scale of 2 means each pixel forms a 2x2 block of tiles, and so on.
 *
 * @return	A comma-separated string containing the level data in a <code>FlxTilemap</code>-friendly format.
 */
const char *FlxTilemap_bitmapToCSV(BitmapData *bitmapData, bool Invert, uint32_t Scale)
{
	BitmapData *bd = NULL;
	Matrix *mtx = NULL;
	uint32_t row = 0;
	uint32_t column = 0;
	uint32_t pixel = 0;
	const char *csv = NULL;
	uint32_t bitmapWidth = 0;
	uint32_t bitmapHeight = 0;
	As3StrOwn csv_own = {0};
	/* Import and scale image if necessary */
	if ((int64_t)Scale > (int64_t)1) {
		bd = bitmapData;
		bitmapData = BitmapData_new(AS3_INT(((Number)bitmapData->width * Scale)), AS3_INT(((Number)bitmapData->height * Scale)), true, 4294967295);
		mtx = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix));
		Matrix_scale((Matrix *)mtx, (Number)(Scale), (Number)(Scale));
		BitmapData_draw((BitmapData *)bitmapData, (const BitmapData *)bd, (const Matrix *)mtx, NULL, NULL, NULL, false);
	}
	/* Walk image and export pixel values */
	row = 0;
	csv = "";
	bitmapWidth = AS3_UINT(bitmapData->width);
	bitmapHeight = AS3_UINT(bitmapData->height);
	while (row < bitmapHeight) {
		column = 0;
		while (column < bitmapWidth) {
			/* Decide if this pixel/tile is solid (1) or not (0) */
			pixel = BitmapData_getPixel((BitmapData *)bitmapData, (int32_t)(column), (int32_t)(row));
			if (((Invert && (((int64_t)pixel > (int64_t)0)))) || ((!Invert && (((int64_t)pixel == (int64_t)0))))) {
				pixel = 1;
			} else {
				pixel = 0;
			}
			/* Write the result to the string */
			if ((int64_t)column == (int64_t)0) {
				if ((int64_t)row == (int64_t)0) {
					csv = AS3_CAT_OWN(&csv_own, as3_str_or_empty(csv), as3_num_str(pixel));
				} else {
					csv = AS3_CAT_OWN(&csv_own, csv, AS3_CAT("\n", as3_num_str(pixel)));
				}
			} else {
				csv = AS3_CAT_OWN(&csv_own, csv, AS3_CAT(", ", as3_num_str(pixel)));
			}
			column++;
		}
		row++;
	}
	return csv;
	return NULL;
}

/**
 * Converts a resource image file to a comma-separated string.
 * Black pixels are flagged as 'solid' by default,
 * non-black pixels are set as non-colliding.
 * Black pixels must be PURE BLACK.
 *
 * @param	ImageFile	An embedded graphic, preferably black and white.
 * @param	Invert		Load white pixels as solid instead.
 * @param	Scale		Default is 1.  Scale of 2 means each pixel forms a 2x2 block of tiles, and so on.
 *
 * @return	A comma-separated string containing the level data in a <code>FlxTilemap</code>-friendly format.
 */
const char *FlxTilemap_imageToCSV(const void *ImageFile, bool Invert, uint32_t Scale)
{
	BitmapData *_t1;
	return (_t1 = ((BitmapData *)any_to_obj(dyn_get_site(&_dx5, NULL, (as3_newv(ImageFile, 0, NULL)), "bitmapData"))), FlxTilemap_bitmapToCSV(_t1, Invert, Scale));
	return NULL;
}

/**
 * An internal function used by the binary auto-tilers.
 *
 * @param	Index		The index of the tile you want to analyze.
 */
void FlxTilemap_autoTile(FlxTilemap *self, uint32_t Index)
{
	AS3_SELF(self);
	if (any_eq(List_get(self->_data, (int32_t)(Index)), any_num(0))) {
		return;
	}
	List_set(self->_data, (int32_t)(Index), any_num(0));
	if (((((int64_t)Index - self->widthInTiles) < 0)) || ((any_to_num(List_get(self->_data, (int32_t)(uint32_t)(((int64_t)Index - self->widthInTiles)))) > 0))) {
		/* UP */
		List_set(self->_data, (int32_t)(Index), any_add(List_get(self->_data, (int32_t)(Index)), any_num(1)));
	}
	if (((as3_mod(Index, self->widthInTiles) >= ((int64_t)self->widthInTiles - 1))) || ((any_to_num(List_get(self->_data, (int32_t)(uint32_t)(((int64_t)Index + 1)))) > 0))) {
		/* RIGHT */
		List_set(self->_data, (int32_t)(Index), any_add(List_get(self->_data, (int32_t)(Index)), any_num(2)));
	}
	if ((((int64_t)((int64_t)Index + self->widthInTiles) >= (int64_t)self->totalTiles)) || ((any_to_num(List_get(self->_data, (int32_t)(uint32_t)(((int64_t)Index + self->widthInTiles)))) > 0))) {
		/* DOWN */
		List_set(self->_data, (int32_t)(Index), any_add(List_get(self->_data, (int32_t)(Index)), any_num(4)));
	}
	if (((as3_mod(Index, self->widthInTiles) <= 0)) || ((any_to_num(List_get(self->_data, (int32_t)(uint32_t)(((int64_t)Index - 1)))) > 0))) {
		/* LEFT */
		List_set(self->_data, (int32_t)(Index), any_add(List_get(self->_data, (int32_t)(Index)), any_num(8)));
	}
	if (((self->auto_ == FlxTilemap_ALT)) && (any_eq(List_get(self->_data, (int32_t)(Index)), any_num(15)))) {
		/* The alternate algo checks for interior corners */
		if ((((as3_mod(Index, self->widthInTiles) > 0)) && (((int64_t)((int64_t)Index + self->widthInTiles) < (int64_t)self->totalTiles))) && ((any_to_num(List_get(self->_data, (int32_t)(uint32_t)(((int64_t)((int64_t)Index + self->widthInTiles) - 1)))) <= 0))) {
			List_set(self->_data, (int32_t)(Index), any_num(1));
		}
		/* BOTTOM LEFT OPEN */
		if ((((as3_mod(Index, self->widthInTiles) > 0)) && ((((int64_t)Index - self->widthInTiles) >= 0))) && ((any_to_num(List_get(self->_data, (int32_t)(uint32_t)(((int64_t)((int64_t)Index - self->widthInTiles) - 1)))) <= 0))) {
			List_set(self->_data, (int32_t)(Index), any_num(2));
		}
		/* TOP LEFT OPEN */
		if ((((as3_mod(Index, self->widthInTiles) < ((int64_t)self->widthInTiles - 1))) && ((((int64_t)Index - self->widthInTiles) >= 0))) && ((any_to_num(List_get(self->_data, (int32_t)(uint32_t)(((int64_t)((int64_t)Index - self->widthInTiles) + 1)))) <= 0))) {
			List_set(self->_data, (int32_t)(Index), any_num(4));
		}
		/* TOP RIGHT OPEN */
		if ((((as3_mod(Index, self->widthInTiles) < ((int64_t)self->widthInTiles - 1))) && (((int64_t)((int64_t)Index + self->widthInTiles) < (int64_t)self->totalTiles))) && ((any_to_num(List_get(self->_data, (int32_t)(uint32_t)(((int64_t)((int64_t)Index + self->widthInTiles) + 1)))) <= 0))) {
			List_set(self->_data, (int32_t)(Index), any_num(8));
		}
		/* BOTTOM RIGHT OPEN */
	}
	List_set(self->_data, (int32_t)(Index), any_add(List_get(self->_data, (int32_t)(Index)), any_num(1)));
}

/**
 * Internal function used in setTileByIndex() and the constructor to update the map.
 *
 * @param	Index		The index of the tile you want to update.
 */
void FlxTilemap_updateTile(FlxTilemap *self, uint32_t Index)
{
	FlxTile *tile = NULL;
	uint32_t rx = 0;
	uint32_t ry = 0;
	As3List *_t1;
	uint32_t _t2;
	Rectangle *_t3;
	AS3_SELF(self);
	tile = AS3_AS(any_to_inst(dyn_index_in(NULL, any_obj(self->_tileObjects), List_get(self->_data, (int32_t)(Index)))), FlxTile);
	if (((tile == NULL)) || !(AS3_NN(FlxTile *, tile)->visible)) {
		List_set(self->_rects, (int32_t)(Index), any_obj(NULL));
		return;
	}
	rx = AS3_UINT((((any_to_num(List_get(self->_data, (int32_t)(Index))) - self->_startingIndex)) * self->_tileWidth));
	ry = 0;
	if ((int64_t)rx >= (int64_t)self->_tiles->width) {
		ry = AS3_UINT(((Number)(AS3_UINT(((Number)rx / self->_tiles->width))) * self->_tileHeight));
		rx = AS3_UINT(as3_mod(rx, self->_tiles->width));
	}
	_t1 = self->_rects, _t2 = Index, _t3 = (Rectangle_alloc((Number)(rx), (Number)(ry), (Number)(self->_tileWidth), (Number)(self->_tileHeight))), List_set(_t1, (int32_t)(_t2), any_rect(_t3));
}

bool FlxTilemap_inited;
void FlxTilemap_static_init(void)
{
	if (FlxTilemap_inited)
		return;
	FlxTilemap_inited = true;
	FlxObject_static_init();
}
