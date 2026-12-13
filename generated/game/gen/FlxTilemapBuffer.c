/* org/flixel/system/FlxTilemapBuffer.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef FlxTilemapBuffer_gcRefs[] = {
	{(uint16_t)offsetof(FlxTilemapBuffer, _pixels), 0},
	{(uint16_t)offsetof(FlxTilemapBuffer, _flashRect), 0},
};
const As3Class FlxTilemapBuffer_class = {
	"FlxTilemapBuffer", NULL, NULL,
	.gcRefs = FlxTilemapBuffer_gcRefs,
	.gcRefCount = 2,
};

FlxTilemapBuffer *FlxTilemapBuffer_new(Number TileWidth, Number TileHeight, uint32_t WidthInTiles, uint32_t HeightInTiles, FlxCamera *Camera)
{
	FlxTilemapBuffer *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxTilemapBuffer_class;
	self->x = NAN;
	self->y = NAN;
	self->width = NAN;
	self->height = NAN;
	FlxTilemapBuffer_ctor(self, TileWidth, TileHeight, WidthInTiles, HeightInTiles, Camera);
	return self;
}

/**
 * Instantiates a new camera-specific buffer for storing the visual tilemap data.
 *
 * @param TileWidth		The width of the tiles in this tilemap.
 * @param TileHeight	The height of the tiles in this tilemap.
 * @param WidthInTiles	How many tiles wide the tilemap is.
 * @param HeightInTiles	How many tiles tall the tilemap is.
 * @param Camera		Which camera this buffer relates to.
 */
void FlxTilemapBuffer_ctor(FlxTilemapBuffer *self, Number TileWidth, Number TileHeight, uint32_t WidthInTiles, uint32_t HeightInTiles, FlxCamera *Camera)
{
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	self->columns = AS3_UINT((FlxU_ceil(((Number)(AS3_NN(FlxCamera *, Camera)->width) / TileWidth)) + 1));
	if (self->columns > WidthInTiles) {
		self->columns = WidthInTiles;
	}
	self->rows = AS3_UINT((FlxU_ceil(((Number)(AS3_NN(FlxCamera *, Camera)->height) / TileHeight)) + 1));
	if (self->rows > HeightInTiles) {
		self->rows = HeightInTiles;
	}
	AS3_STORE_FIELD(BitmapData *, self, self->_pixels, BitmapData_new(AS3_INT((self->columns * TileWidth)), AS3_INT((self->rows * TileHeight)), true, 0));
	self->width = self->_pixels->width;
	self->height = self->_pixels->height;
	AS3_STORE_FIELD(Rectangle *, self, self->_flashRect, Rectangle_alloc(0, 0, self->width, self->height));
	self->dirty = true;
}

/**
 * Clean up memory.
 */
void FlxTilemapBuffer_destroy(FlxTilemapBuffer *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(BitmapData *, self, self->_pixels, NULL);
}

/**
 * Fill the buffer with the specified color.
 * Default value is transparent.
 *
 * @param	Color	What color to fill with, in 0xAARRGGBB hex format.
 */
void FlxTilemapBuffer_fill(FlxTilemapBuffer *self, uint32_t Color)
{
	AS3_SELF(self);
	BitmapData_fillRect((BitmapData *)self->_pixels, (*self->_flashRect), Color);
}

/**
 * Read-only, nab the actual buffer <code>BitmapData</code> object.
 *
 * @return	The buffer bitmap data.
 */
BitmapData *FlxTilemapBuffer_get_pixels(FlxTilemapBuffer *self)
{
	AS3_SELF(self);
	return self->_pixels;
	return NULL;
}

/**
 * Just stamps this buffer onto the specified camera at the specified location.
 *
 * @param	Camera		Which camera to draw the buffer onto.
 * @param	FlashPoint	Where to draw the buffer at in camera coordinates.
 */
void FlxTilemapBuffer_draw(FlxTilemapBuffer *self, FlxCamera *Camera, Point *FlashPoint)
{
	AS3_SELF(self);
	BitmapData_copyPixels((BitmapData *)(AS3_NN(FlxCamera *, Camera)->buffer), (const BitmapData *)self->_pixels, (*self->_flashRect), (*FlashPoint), true);
}

void FlxTilemapBuffer_static_init(void)
{
}
