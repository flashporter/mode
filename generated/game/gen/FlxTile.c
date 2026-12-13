/* org/flixel/system/FlxTile.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxTile_gvt = {
	.FlxBasic_destroy = (void *)FlxTile_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxBasic_update,
	.FlxBasic_postUpdate = (void *)FlxObject_postUpdate,
	.FlxBasic_draw = (void *)FlxObject_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxObject_onScreen,
	.FlxObject_hurt = (void *)FlxObject_hurt,
};
static const As3GcRef FlxTile_gcRefs[] = {
	{(uint16_t)offsetof(FlxTile, cameras), 0},
	{(uint16_t)offsetof(FlxTile, velocity), 0},
	{(uint16_t)offsetof(FlxTile, acceleration), 0},
	{(uint16_t)offsetof(FlxTile, drag), 0},
	{(uint16_t)offsetof(FlxTile, maxVelocity), 0},
	{(uint16_t)offsetof(FlxTile, scrollFactor), 0},
	{(uint16_t)offsetof(FlxTile, _point), 0},
	{(uint16_t)offsetof(FlxTile, _rect), 0},
	{(uint16_t)offsetof(FlxTile, last), 0},
	{(uint16_t)offsetof(FlxTile, path), 0},
	{(uint16_t)offsetof(FlxTile, callback), 1},
	{(uint16_t)offsetof(FlxTile, filter), 0},
	{(uint16_t)offsetof(FlxTile, tilemap), 0},
};
const As3Class FlxTile_class = {
	"FlxTile", &FlxObject_class, NULL,
	.gvt = &FlxTile_gvt,
	.gcRefs = FlxTile_gcRefs,
	.gcRefCount = 13,
};

FlxTile *FlxTile_new(FlxTilemap *Tilemap, uint32_t Index, Number Width, Number Height, bool Visible, uint32_t AllowCollisions)
{
	if (!FlxTile_inited)
		FlxTile_static_init();
	FlxTile *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxTile_class;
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
	AS3_STORE_WB_ANY(self->callback, ANY_NULL);
	FlxTile_ctor(self, Tilemap, Index, Width, Height, Visible, AllowCollisions);
	return self;
}

/**
 * Instantiate this new tile object.  This is usually called from <code>FlxTilemap.loadMap()</code>.
 *
 * @param Tilemap			A reference to the tilemap object creating the tile.
 * @param Index				The actual core map data index for this tile type.
 * @param Width				The width of the tile.
 * @param Height			The height of the tile.
 * @param Visible			Whether the tile is visible or not.
 * @param AllowCollisions	The collision flags for the object.  By default this value is ANY or NONE depending on the parameters sent to loadMap().
 */
void FlxTile_ctor(FlxTile *self, FlxTilemap *Tilemap, uint32_t Index, Number Width, Number Height, bool Visible, uint32_t AllowCollisions)
{
	SUPER(FlxObject_ctor((FlxObject *)self, 0, 0, Width, Height));
	self->immovable = true;
	self->moves = false;
	AS3_STORE_WB_ANY(self->callback, any_obj(NULL));
	AS3_STORE_FIELD(const void *, self, self->filter, NULL);
	AS3_STORE_FIELD(FlxTilemap *, self, self->tilemap, Tilemap);
	self->index_ = Index;
	self->visible = Visible;
	self->allowCollisions = AllowCollisions;
	self->mapIndex = 0;
}

/**
 * Clean up memory.
 */
void FlxTile_destroy(FlxTile *self)
{
	AS3_SELF(self);
	SUPER(FlxObject_destroy((FlxObject *)self));
	AS3_STORE_WB_ANY(self->callback, any_obj(NULL));
	AS3_STORE_FIELD(FlxTilemap *, self, self->tilemap, NULL);
}

bool FlxTile_inited;
void FlxTile_static_init(void)
{
	if (FlxTile_inited)
		return;
	FlxTile_inited = true;
	FlxObject_static_init();
}
