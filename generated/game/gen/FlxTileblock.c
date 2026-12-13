/* org/flixel/FlxTileblock.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxTileblock_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxBasic_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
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
static const As3GcRef FlxTileblock_gcRefs[] = {
	{(uint16_t)offsetof(FlxTileblock, cameras), 0},
	{(uint16_t)offsetof(FlxTileblock, velocity), 0},
	{(uint16_t)offsetof(FlxTileblock, acceleration), 0},
	{(uint16_t)offsetof(FlxTileblock, drag), 0},
	{(uint16_t)offsetof(FlxTileblock, maxVelocity), 0},
	{(uint16_t)offsetof(FlxTileblock, scrollFactor), 0},
	{(uint16_t)offsetof(FlxTileblock, _point), 0},
	{(uint16_t)offsetof(FlxTileblock, _rect), 0},
	{(uint16_t)offsetof(FlxTileblock, last), 0},
	{(uint16_t)offsetof(FlxTileblock, path), 0},
	{(uint16_t)offsetof(FlxTileblock, origin), 0},
	{(uint16_t)offsetof(FlxTileblock, offset), 0},
	{(uint16_t)offsetof(FlxTileblock, scale), 0},
	{(uint16_t)offsetof(FlxTileblock, blend), 0},
	{(uint16_t)offsetof(FlxTileblock, framePixels), 0},
	{(uint16_t)offsetof(FlxTileblock, _animations), 0},
	{(uint16_t)offsetof(FlxTileblock, _curAnim), 0},
	{(uint16_t)offsetof(FlxTileblock, _callback), 1},
	{(uint16_t)offsetof(FlxTileblock, _pixels), 0},
	{(uint16_t)offsetof(FlxTileblock, _flashPoint), 0},
	{(uint16_t)offsetof(FlxTileblock, _flashRect), 0},
	{(uint16_t)offsetof(FlxTileblock, _flashRect2), 0},
	{(uint16_t)offsetof(FlxTileblock, _flashPointZero), 0},
	{(uint16_t)offsetof(FlxTileblock, _colorTransform), 0},
	{(uint16_t)offsetof(FlxTileblock, _matrix), 0},
};
const As3Class FlxTileblock_class = {
	"FlxTileblock", &FlxSprite_class, NULL,
	.gvt = &FlxTileblock_gvt,
	.gcRefs = FlxTileblock_gcRefs,
	.gcRefCount = 25,
};

FlxTileblock *FlxTileblock_new(int32_t X, int32_t Y, uint32_t Width, uint32_t Height)
{
	if (!FlxTileblock_inited)
		FlxTileblock_static_init();
	FlxTileblock *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxTileblock_class;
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
	FlxTileblock_ctor(self, X, Y, Width, Height);
	return self;
}

/**
 * Creates a new <code>FlxBlock</code> object with the specified position and size.
 *
 * @param	X			The X position of the block.
 * @param	Y			The Y position of the block.
 * @param	Width		The width of the block.
 * @param	Height		The height of the block.
 */
void FlxTileblock_ctor(FlxTileblock *self, int32_t X, int32_t Y, uint32_t Width, uint32_t Height)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	FlxSprite_makeGraphic((FlxSprite *)self, Width, Height, 0, true, NULL);
	self->active = false;
	self->immovable = true;
}

/**
 * Fills the block with a randomly arranged selection of graphics from the image provided.
 *
 * @param	TileGraphic 	The graphic class that contains the tiles that should fill this block.
 * @param	TileWidth		The width of a single tile in the graphic.
 * @param	TileHeight		The height of a single tile in the graphic.
 * @param	Empties			The number of "empty" tiles to add to the auto-fill algorithm (e.g. 8 tiles + 4 empties = 1/3 of block will be open holes).
 */
FlxTileblock *FlxTileblock_loadTiles(FlxTileblock *self, const void *TileGraphic, uint32_t TileWidth, uint32_t TileHeight, uint32_t Empties)
{
	FlxSprite *sprite = NULL;
	uint32_t spriteWidth = 0;
	uint32_t spriteHeight = 0;
	uint32_t total = 0;
	bool regen = false;
	uint32_t row = 0;
	uint32_t column = 0;
	uint32_t destinationX = 0;
	uint32_t destinationY = 0;
	uint32_t widthInTiles = 0;
	uint32_t heightInTiles = 0;
	Number _t1;
	Number _t2;
	AS3_SELF(self);
	if (TileGraphic == NULL) {
		return self;
	}
	/* First create a tile brush */
	sprite = FlxSprite_loadGraphic((FlxSprite *)(FlxSprite_new(0, 0, NULL)), TileGraphic, true, false, TileWidth, TileHeight, false);
	spriteWidth = AS3_UINT(AS3_NN(FlxSprite *, sprite)->width);
	spriteHeight = AS3_UINT(AS3_NN(FlxSprite *, sprite)->height);
	total = (uint32_t)(((int64_t)(AS3_NN(FlxSprite *, sprite)->frames) + Empties));
	/* Then prep the "canvas" as it were (just doublechecking that the size is on tile boundaries) */
	regen = false;
	if (as3_mod(self->width, AS3_NN(FlxSprite *, sprite)->width) != 0) {
		self->width = ((Number)(AS3_UINT((((Number)self->width / spriteWidth) + 1))) * spriteWidth);
		regen = true;
	}
	if (as3_mod(self->height, AS3_NN(FlxSprite *, sprite)->height) != 0) {
		self->height = ((Number)(AS3_UINT((((Number)self->height / spriteHeight) + 1))) * spriteHeight);
		regen = true;
	}
	if (regen) {
		FlxSprite_makeGraphic((FlxSprite *)self, AS3_UINT(self->width), AS3_UINT(self->height), 0, true, NULL);
	} else {
		FlxSprite_fill((FlxSprite *)self, 0);
	}
	/* Stamp random tiles onto the canvas */
	row = 0;
	destinationY = 0;
	widthInTiles = AS3_UINT(((Number)self->width / spriteWidth));
	heightInTiles = AS3_UINT(((Number)self->height / spriteHeight));
	while (row < heightInTiles) {
		destinationX = 0;
		column = 0;
		while (column < widthInTiles) {
			if ((FlxG_random() * total) > Empties) {
				FlxSprite_randomFrame((FlxSprite *)sprite);
				FlxSprite_drawFrame((FlxSprite *)sprite, false);
				FlxSprite_stamp((FlxSprite *)self, sprite, (int32_t)(destinationX), (int32_t)(destinationY));
			}
			_t1 = ((int64_t)destinationX + spriteWidth), destinationX = AS3_UINT(_t1), _t1;
			column++;
		}
		_t2 = ((int64_t)destinationY + spriteHeight), destinationY = AS3_UINT(_t2), _t2;
		row++;
	}
	return self;
	return NULL;
}

bool FlxTileblock_inited;
void FlxTileblock_static_init(void)
{
	if (FlxTileblock_inited)
		return;
	FlxTileblock_inited = true;
	FlxSprite_static_init();
}
