/* org/flixel/FlxObject.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

uint32_t FlxObject_LEFT;
uint32_t FlxObject_RIGHT;
uint32_t FlxObject_UP;
uint32_t FlxObject_DOWN;
uint32_t FlxObject_NONE = 0;
uint32_t FlxObject_CEILING;
uint32_t FlxObject_FLOOR;
uint32_t FlxObject_WALL;
uint32_t FlxObject_ANY;
Number FlxObject_OVERLAP_BIAS = 4;
uint32_t FlxObject_PATH_FORWARD;
uint32_t FlxObject_PATH_BACKWARD;
uint32_t FlxObject_PATH_LOOP_FORWARD;
uint32_t FlxObject_PATH_LOOP_BACKWARD;
uint32_t FlxObject_PATH_YOYO;
uint32_t FlxObject_PATH_HORIZONTAL_ONLY;
uint32_t FlxObject_PATH_VERTICAL_ONLY;
FlxPoint *FlxObject__pZero;

static const GameVT FlxObject_gvt = {
	.FlxBasic_destroy = (void *)FlxObject_destroy,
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
static const As3GcRef FlxObject_gcRefs[] = {
	{(uint16_t)offsetof(FlxObject, cameras), 0},
	{(uint16_t)offsetof(FlxObject, velocity), 0},
	{(uint16_t)offsetof(FlxObject, acceleration), 0},
	{(uint16_t)offsetof(FlxObject, drag), 0},
	{(uint16_t)offsetof(FlxObject, maxVelocity), 0},
	{(uint16_t)offsetof(FlxObject, scrollFactor), 0},
	{(uint16_t)offsetof(FlxObject, _point), 0},
	{(uint16_t)offsetof(FlxObject, _rect), 0},
	{(uint16_t)offsetof(FlxObject, last), 0},
	{(uint16_t)offsetof(FlxObject, path), 0},
};
const As3Class FlxObject_class = {
	"FlxObject", &FlxBasic_class, NULL,
	.gvt = &FlxObject_gvt,
	.gcRefs = FlxObject_gcRefs,
	.gcRefCount = 10,
};

FlxObject *FlxObject_new(Number X, Number Y, Number Width, Number Height)
{
	if (!FlxObject_inited)
		FlxObject_static_init();
	FlxObject *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxObject_class;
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
	FlxObject_ctor(self, X, Y, Width, Height);
	return self;
}

/**
 * Instantiates a <code>FlxObject</code>.
 *
 * @param	X		The X-coordinate of the point in space.
 * @param	Y		The Y-coordinate of the point in space.
 * @param	Width	Desired width of the rectangle.
 * @param	Height	Desired height of the rectangle.
 */
void FlxObject_ctor(FlxObject *self, Number X, Number Y, Number Width, Number Height)
{
	SUPER(FlxBasic_ctor((FlxBasic *)self));
	self->x = X;
	self->y = Y;
	AS3_STORE_FIELD(FlxPoint *, self, self->last, FlxPoint_new(self->x, self->y));
	self->width = Width;
	self->height = Height;
	self->mass = 1.0;
	self->elasticity = 0.0;
	self->immovable = false;
	self->moves = true;
	self->touching = FlxObject_NONE;
	self->wasTouching = FlxObject_NONE;
	self->allowCollisions = FlxObject_ANY;
	AS3_STORE_FIELD(FlxPoint *, self, self->velocity, FlxPoint_new(0, 0));
	AS3_STORE_FIELD(FlxPoint *, self, self->acceleration, FlxPoint_new(0, 0));
	AS3_STORE_FIELD(FlxPoint *, self, self->drag, FlxPoint_new(0, 0));
	AS3_STORE_FIELD(FlxPoint *, self, self->maxVelocity, FlxPoint_new(10000, 10000));
	self->angle = 0;
	self->angularVelocity = 0;
	self->angularAcceleration = 0;
	self->angularDrag = 0;
	self->maxAngular = 10000;
	AS3_STORE_FIELD(FlxPoint *, self, self->scrollFactor, FlxPoint_new(1.0, 1.0));
	self->_flicker = false;
	self->_flickerTimer = 0;
	AS3_STORE_FIELD(FlxPoint *, self, self->_point, FlxPoint_new(0, 0));
	AS3_STORE_FIELD(FlxRect *, self, self->_rect, FlxRect_new(0, 0, 0, 0));
	AS3_STORE_FIELD(FlxPath *, self, self->path, NULL);
	self->pathSpeed = 0;
	self->pathAngle = 0;
}

/**
 * Override this function to null out variables or
 * manually call destroy() on class members if necessary.
 * Don't forget to call super.destroy()!
 */
void FlxObject_destroy(FlxObject *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(FlxPoint *, self, self->velocity, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->acceleration, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->drag, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->maxVelocity, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->scrollFactor, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->_point, NULL);
	AS3_STORE_FIELD(FlxRect *, self, self->_rect, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->last, NULL);
	AS3_STORE_FIELD(As3List *, self, self->cameras, NULL);
	if (self->path != NULL) {
		FlxPath_destroy((FlxPath *)self->path);
	}
	AS3_STORE_FIELD(FlxPath *, self, self->path, NULL);
}

/**
 * Pre-update is called right before <code>update()</code> on each object in the game loop.
 * In <code>FlxObject</code> it controls the flicker timer,
 * tracking the last coordinates for collision purposes,
 * and checking if the object is moving along a path or not.
 */
void FlxObject_preUpdate(FlxObject *self)
{
	AS3_SELF(self);
	FlxBasic__ACTIVECOUNT++;
	if (self->_flickerTimer != 0) {
		if (self->_flickerTimer > 0) {
			self->_flickerTimer = (self->_flickerTimer - FlxG_elapsed);
			if (self->_flickerTimer <= 0) {
				self->_flickerTimer = 0;
				self->_flicker = false;
			}
		}
	}
	AS3_NN(FlxPoint *, self->last)->x = self->x;
	AS3_NN(FlxPoint *, self->last)->y = self->y;
	if ((((self->path != NULL)) && ((self->pathSpeed != 0))) && (!any_is_null(List_get(AS3_NN(FlxPath *, self->path)->nodes, self->_pathNodeIndex)))) {
		FlxObject_updatePathMotion((FlxObject *)self);
	}
}

/**
 * Post-update is called right after <code>update()</code> on each object in the game loop.
 * In <code>FlxObject</code> this function handles integrating the objects motion
 * based on the velocity and acceleration settings, and tracking/clearing the <code>touching</code> flags.
 */
void FlxObject_postUpdate(FlxObject *self)
{
	AS3_SELF(self);
	if (self->moves) {
		FlxObject_updateMotion((FlxObject *)self);
	}
	self->wasTouching = self->touching;
	self->touching = FlxObject_NONE;
}

/**
 * Internal function for updating the position and speed of this object.
 * Useful for cases when you need to update this but are buried down in too many supers.
 * Does a slightly fancier-than-normal integration to help with higher fidelity framerate-independenct motion.
 */
void FlxObject_updateMotion(FlxObject *self)
{
	Number delta = NAN;
	Number velocityDelta = NAN;
	AS3_SELF(self);
	velocityDelta = ((Number)((FlxU_computeVelocity(self->angularVelocity, self->angularAcceleration, self->angularDrag, self->maxAngular) - self->angularVelocity)) / 2);
	self->angularVelocity += velocityDelta;
	self->angle += (self->angularVelocity * FlxG_elapsed);
	self->angularVelocity += velocityDelta;
	velocityDelta = ((Number)((FlxU_computeVelocity(AS3_NN(FlxPoint *, self->velocity)->x, AS3_NN(FlxPoint *, self->acceleration)->x, AS3_NN(FlxPoint *, self->drag)->x, AS3_NN(FlxPoint *, self->maxVelocity)->x) - AS3_NN(FlxPoint *, self->velocity)->x)) / 2);
	AS3_NN(FlxPoint *, self->velocity)->x += velocityDelta;
	delta = (AS3_NN(FlxPoint *, self->velocity)->x * FlxG_elapsed);
	AS3_NN(FlxPoint *, self->velocity)->x += velocityDelta;
	self->x += delta;
	velocityDelta = ((Number)((FlxU_computeVelocity(AS3_NN(FlxPoint *, self->velocity)->y, AS3_NN(FlxPoint *, self->acceleration)->y, AS3_NN(FlxPoint *, self->drag)->y, AS3_NN(FlxPoint *, self->maxVelocity)->y) - AS3_NN(FlxPoint *, self->velocity)->y)) / 2);
	AS3_NN(FlxPoint *, self->velocity)->y += velocityDelta;
	delta = (AS3_NN(FlxPoint *, self->velocity)->y * FlxG_elapsed);
	AS3_NN(FlxPoint *, self->velocity)->y += velocityDelta;
	self->y += delta;
}

/**
 * Rarely called, and in this case just increments the visible objects count and calls <code>drawDebug()</code> if necessary.
 */
void FlxObject_draw(FlxObject *self)
{
	FlxCamera *camera = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if (self->cameras == NULL) {
		AS3_STORE_FIELD(As3List *, self, self->cameras, FlxG_cameras);
	}
	i = 0;
	l = AS3_NN(As3List *, self->cameras)->length;
	while (i < l) {
		camera = AS3_ITEM_TO(FlxCamera *, (_t1 = self->cameras, _t2 = i++, List_get(_t1, (int32_t)(_t2))), (_t1 = self->cameras, _t2 = i++, List_getObj(_t1, (int32_t)(_t2))), &FlxCamera_class);
		if (!(V_FlxObject_onScreen(self, camera))) {
			continue;
		}
		FlxBasic__VISIBLECOUNT++;
		if (FlxG_visualDebug && !self->ignoreDrawDebug) {
			V_FlxBasic_drawDebug(self, camera);
		}
	}
}

/**
 * Override this function to draw custom "debug mode" graphics to the
 * specified camera while the debugger's visual mode is toggled on.
 *
 * @param	Camera	Which camera to draw the debug visuals to.
 */
void FlxObject_drawDebug(FlxObject *self, FlxCamera *Camera)
{
	Number boundingBoxX = NAN;
	Number boundingBoxY = NAN;
	int32_t boundingBoxWidth = 0;
	int32_t boundingBoxHeight = 0;
	Graphics *gfx = NULL;
	uint32_t boundingBoxColor = 0;
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	BitmapData *_t5;
	Matrix *_t6;
	AS3_SELF(self);
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	/* get bounding box coordinates */
	boundingBoxX = (_t1 = self->x, (_t1 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->x * AS3_NN(FlxPoint *, self->scrollFactor)->x))));
	/* copied from getScreenXY() */
	boundingBoxY = (_t2 = self->y, (_t2 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->y * AS3_NN(FlxPoint *, self->scrollFactor)->y))));
	boundingBoxX = AS3_INT((boundingBoxX + ((((boundingBoxX > 0)) ? 0.0000001 : (-0.0000001)))));
	boundingBoxY = AS3_INT((boundingBoxY + ((((boundingBoxY > 0)) ? 0.0000001 : (-0.0000001)))));
	boundingBoxWidth = AS3_INT((((_t3 = self->width, (_t3 != AS3_INT(self->width)))) ? self->width : (self->width - 1)));
	boundingBoxHeight = AS3_INT((((_t4 = self->height, (_t4 != AS3_INT(self->height)))) ? self->height : (self->height - 1)));
	/* fill static graphics object with square shape */
	gfx = FlxG_flashGfx;
	Graphics_clear((Graphics *)gfx);
	Graphics_moveTo((Graphics *)gfx, boundingBoxX, boundingBoxY);
	if (self->allowCollisions != 0) {
		if (self->allowCollisions != FlxObject_ANY) {
			boundingBoxColor = FlxG_PINK;
		}
		if (self->immovable) {
			boundingBoxColor = FlxG_GREEN;
		} else {
			boundingBoxColor = FlxG_RED;
		}
	} else {
		boundingBoxColor = FlxG_BLUE;
	}
	Graphics_lineStyle((Graphics *)gfx, 1, boundingBoxColor, 0.5, false, "normal", NULL, NULL, 3);
	Graphics_lineTo((Graphics *)gfx, (boundingBoxX + boundingBoxWidth), boundingBoxY);
	Graphics_lineTo((Graphics *)gfx, (boundingBoxX + boundingBoxWidth), (boundingBoxY + boundingBoxHeight));
	Graphics_lineTo((Graphics *)gfx, boundingBoxX, (boundingBoxY + boundingBoxHeight));
	Graphics_lineTo((Graphics *)gfx, boundingBoxX, boundingBoxY);
	/* draw graphics shape to camera buffer */
	_t5 = AS3_NN(FlxCamera *, Camera)->buffer, _t6 = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix)), DisplayObject_drawOnto((DisplayObject *)FlxG_flashGfxSprite, _t5, false, _t6, false, as3_copy((ColorTransform[]){{1, 1, 1, 1, 0, 0, 0, 0}}, sizeof(ColorTransform)), NULL, NULL, false);
}

/**
 * Call this function to give this object a path to follow.
 * If the path does not have at least one node in it, this function
 * will log a warning message and return.
 *
 * @param	Path		The <code>FlxPath</code> you want this object to follow.
 * @param	Speed		How fast to travel along the path in pixels per second.
 * @param	Mode		Optional, controls the behavior of the object following the path using the path behavior constants.  Can use multiple flags at once, for example PATH_YOYO|PATH_HORIZONTAL_ONLY will make an object move back and forth along the X axis of the path only.
 * @param	AutoRotate	Automatically point the object toward the next node.  Assumes the graphic is pointing upward.  Default behavior is false, or no automatic rotation.
 */
void FlxObject_followPath(FlxObject *self, FlxPath *Path, Number Speed, uint32_t Mode, bool AutoRotate)
{
	AS3_SELF(self);
	if ((int64_t)(AS3_NN(As3List *, AS3_NN(FlxPath *, Path)->nodes)->length) <= (int64_t)0) {
		FlxG_log(any_str("WARNING: Paths need at least one node in them to be followed."));
		return;
	}
	AS3_STORE_FIELD(FlxPath *, self, self->path, Path);
	self->pathSpeed = FlxU_abs(Speed);
	self->_pathMode = Mode;
	self->_pathRotate = AutoRotate;
	/* get starting node */
	if (((self->_pathMode == FlxObject_PATH_BACKWARD)) || ((self->_pathMode == FlxObject_PATH_LOOP_BACKWARD))) {
		self->_pathNodeIndex = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, AS3_NN(FlxPath *, self->path)->nodes)->length) - 1));
		self->_pathInc = (-1);
	} else {
		self->_pathNodeIndex = 0;
		self->_pathInc = 1;
	}
}

/**
 * Tells this object to stop following the path its on.
 *
 * @param	DestroyPath		Tells this function whether to call destroy on the path object.  Default value is false.
 */
void FlxObject_stopFollowingPath(FlxObject *self, bool DestroyPath)
{
	AS3_SELF(self);
	self->pathSpeed = 0;
	if (DestroyPath && ((self->path != NULL))) {
		FlxPath_destroy((FlxPath *)self->path);
		AS3_STORE_FIELD(FlxPath *, self, self->path, NULL);
	}
}

/**
 * Internal function that decides what node in the path to aim for next based on the behavior flags.
 *
 * @return	The node (a <code>FlxPoint</code> object) we are aiming for next.
 */
FlxPoint *FlxObject_advancePath(FlxObject *self, bool Snap)
{
	FlxPoint *oldNode = NULL;
	AS3_SELF(self);
	if (Snap) {
		oldNode = AS3_ITEM_TO(FlxPoint *, List_get(AS3_NN(FlxPath *, self->path)->nodes, self->_pathNodeIndex), List_getObj(AS3_NN(FlxPath *, self->path)->nodes, self->_pathNodeIndex), &FlxPoint_class);
		if (oldNode != NULL) {
			if ((((int32_t)(self->_pathMode) & (int32_t)(FlxObject_PATH_VERTICAL_ONLY))) == 0) {
				self->x = (AS3_NN(FlxPoint *, oldNode)->x - (self->width * 0.5));
			}
			if ((((int32_t)(self->_pathMode) & (int32_t)(FlxObject_PATH_HORIZONTAL_ONLY))) == 0) {
				self->y = (AS3_NN(FlxPoint *, oldNode)->y - (self->height * 0.5));
			}
		}
	}
	self->_pathNodeIndex += self->_pathInc;
	if ((((int32_t)(self->_pathMode) & (int32_t)(FlxObject_PATH_BACKWARD))) > 0) {
		if (self->_pathNodeIndex < 0) {
			self->_pathNodeIndex = 0;
			self->pathSpeed = 0;
		}
	} else if ((((int32_t)(self->_pathMode) & (int32_t)(FlxObject_PATH_LOOP_FORWARD))) > 0) {
		if ((int64_t)self->_pathNodeIndex >= (int64_t)(AS3_NN(As3List *, AS3_NN(FlxPath *, self->path)->nodes)->length)) {
			self->_pathNodeIndex = 0;
		}
	} else if ((((int32_t)(self->_pathMode) & (int32_t)(FlxObject_PATH_LOOP_BACKWARD))) > 0) {
		if (self->_pathNodeIndex < 0) {
			self->_pathNodeIndex = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, AS3_NN(FlxPath *, self->path)->nodes)->length) - 1));
			if (self->_pathNodeIndex < 0) {
				self->_pathNodeIndex = 0;
			}
		}
	} else if ((((int32_t)(self->_pathMode) & (int32_t)(FlxObject_PATH_YOYO))) > 0) {
		if (self->_pathInc > 0) {
			if ((int64_t)self->_pathNodeIndex >= (int64_t)(AS3_NN(As3List *, AS3_NN(FlxPath *, self->path)->nodes)->length)) {
				self->_pathNodeIndex = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, AS3_NN(FlxPath *, self->path)->nodes)->length) - 2));
				if (self->_pathNodeIndex < 0) {
					self->_pathNodeIndex = 0;
				}
				self->_pathInc = AS3_INT((-(Number)self->_pathInc));
			}
		} else if (self->_pathNodeIndex < 0) {
			self->_pathNodeIndex = 1;
			if ((int64_t)self->_pathNodeIndex >= (int64_t)(AS3_NN(As3List *, AS3_NN(FlxPath *, self->path)->nodes)->length)) {
				self->_pathNodeIndex = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, AS3_NN(FlxPath *, self->path)->nodes)->length) - 1));
			}
			if (self->_pathNodeIndex < 0) {
				self->_pathNodeIndex = 0;
			}
			self->_pathInc = AS3_INT((-(Number)self->_pathInc));
		}
	} else {
		if ((int64_t)self->_pathNodeIndex >= (int64_t)(AS3_NN(As3List *, AS3_NN(FlxPath *, self->path)->nodes)->length)) {
			self->_pathNodeIndex = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, AS3_NN(FlxPath *, self->path)->nodes)->length) - 1));
			self->pathSpeed = 0;
		}
	}
	return AS3_ITEM_TO(FlxPoint *, List_get(AS3_NN(FlxPath *, self->path)->nodes, self->_pathNodeIndex), List_getObj(AS3_NN(FlxPath *, self->path)->nodes, self->_pathNodeIndex), &FlxPoint_class);
	return NULL;
}

/**
 * Internal function for moving the object along the path.
 * Generally this function is called automatically by <code>preUpdate()</code>.
 * The first half of the function decides if the object can advance to the next node in the path,
 * while the second half handles actually picking a velocity toward the next node.
 */
void FlxObject_updatePathMotion(FlxObject *self)
{
	FlxPoint *node = NULL;
	Number deltaX = NAN;
	Number deltaY = NAN;
	bool horizontalOnly = false;
	bool verticalOnly = false;
	AS3_SELF(self);
	/* first check if we need to be pointing at the next node yet */
	AS3_NN(FlxPoint *, self->_point)->x = (self->x + (self->width * 0.5));
	AS3_NN(FlxPoint *, self->_point)->y = (self->y + (self->height * 0.5));
	node = AS3_ITEM_TO(FlxPoint *, List_get(AS3_NN(FlxPath *, self->path)->nodes, self->_pathNodeIndex), List_getObj(AS3_NN(FlxPath *, self->path)->nodes, self->_pathNodeIndex), &FlxPoint_class);
	deltaX = (AS3_NN(FlxPoint *, node)->x - AS3_NN(FlxPoint *, self->_point)->x);
	deltaY = (AS3_NN(FlxPoint *, node)->y - AS3_NN(FlxPoint *, self->_point)->y);
	horizontalOnly = ((((int32_t)(self->_pathMode) & (int32_t)(FlxObject_PATH_HORIZONTAL_ONLY))) > 0);
	verticalOnly = ((((int32_t)(self->_pathMode) & (int32_t)(FlxObject_PATH_VERTICAL_ONLY))) > 0);
	if (horizontalOnly) {
		if (((((deltaX > 0)) ? deltaX : (-deltaX))) < (self->pathSpeed * FlxG_elapsed)) {
			node = FlxObject_advancePath((FlxObject *)self, true);
		}
	} else if (verticalOnly) {
		if (((((deltaY > 0)) ? deltaY : (-deltaY))) < (self->pathSpeed * FlxG_elapsed)) {
			node = FlxObject_advancePath((FlxObject *)self, true);
		}
	} else {
		if (Math_sqrt(((deltaX * deltaX) + (deltaY * deltaY))) < (self->pathSpeed * FlxG_elapsed)) {
			node = FlxObject_advancePath((FlxObject *)self, true);
		}
	}
	/* then just move toward the current node at the requested speed */
	if (self->pathSpeed != 0) {
		/* set velocity based on path mode */
		AS3_NN(FlxPoint *, self->_point)->x = (self->x + (self->width * 0.5));
		AS3_NN(FlxPoint *, self->_point)->y = (self->y + (self->height * 0.5));
		if (horizontalOnly || ((AS3_NN(FlxPoint *, self->_point)->y == AS3_NN(FlxPoint *, node)->y))) {
			AS3_NN(FlxPoint *, self->velocity)->x = (((AS3_NN(FlxPoint *, self->_point)->x < AS3_NN(FlxPoint *, node)->x)) ? self->pathSpeed : (-self->pathSpeed));
			if (AS3_NN(FlxPoint *, self->velocity)->x < 0) {
				self->pathAngle = (-90);
			} else {
				self->pathAngle = 90;
			}
			if (!horizontalOnly) {
				AS3_NN(FlxPoint *, self->velocity)->y = 0;
			}
		} else if (verticalOnly || ((AS3_NN(FlxPoint *, self->_point)->x == AS3_NN(FlxPoint *, node)->x))) {
			AS3_NN(FlxPoint *, self->velocity)->y = (((AS3_NN(FlxPoint *, self->_point)->y < AS3_NN(FlxPoint *, node)->y)) ? self->pathSpeed : (-self->pathSpeed));
			if (AS3_NN(FlxPoint *, self->velocity)->y < 0) {
				self->pathAngle = 0;
			} else {
				self->pathAngle = 180;
			}
			if (!verticalOnly) {
				AS3_NN(FlxPoint *, self->velocity)->x = 0;
			}
		} else {
			self->pathAngle = FlxU_getAngle(self->_point, node);
			FlxU_rotatePoint(0, self->pathSpeed, 0, 0, self->pathAngle, self->velocity);
		}
		/* then set object rotation if necessary */
		if (self->_pathRotate) {
			self->angularVelocity = 0;
			self->angularAcceleration = 0;
			self->angle = self->pathAngle;
		}
	}
}

/**
 * Checks to see if some <code>FlxObject</code> overlaps this <code>FlxObject</code> or <code>FlxGroup</code>.
 * If the group has a LOT of things in it, it might be faster to use <code>FlxG.overlaps()</code>.
 * WARNING: Currently tilemaps do NOT support screen space overlap checks!
 *
 * @param	ObjectOrGroup	The object or group being tested.
 * @param	InScreenSpace	Whether to take scroll factors into account when checking for overlap.  Default is false, or "only compare in world space."
 * @param	Camera			Specify which game camera you want.  If null getScreenXY() will just grab the first global camera.
 *
 * @return	Whether or not the two objects overlap.
 */
bool FlxObject_overlaps(FlxObject *self, FlxBasic *ObjectOrGroup, bool InScreenSpace, FlxCamera *Camera)
{
	bool results = false;
	uint32_t i = 0;
	As3List *members = NULL;
	FlxObject *object = NULL;
	FlxPoint *objectScreenPos = NULL;
	As3List *_t1;
	uint32_t _t2;
	FlxBasic *_t3;
	AS3_SELF(self);
	if (as3_is((void *)ObjectOrGroup, &FlxGroup_class)) {
		results = false;
		i = 0;
		members = AS3_NN(FlxGroup *, (AS3_AS((void *)ObjectOrGroup, FlxGroup)))->members;
		while ((int64_t)i < (int64_t)4) {
			if (_t3 = AS3_ITEM_TO(FlxBasic *, (_t1 = members, _t2 = i++, List_get(_t1, (int32_t)(_t2))), (_t1 = members, _t2 = i++, List_getObj(_t1, (int32_t)(_t2))), &FlxBasic_class), V_FlxObject_overlaps(self, _t3, InScreenSpace, Camera)) {
				results = true;
			}
		}
		return results;
	}
	if (as3_is((void *)ObjectOrGroup, &FlxTilemap_class)) {
		/* Since tilemap's have to be the caller, not the target, to do proper tile-based collisions, */
		/* we redirect the call to the tilemap overlap here. */
		return V_FlxObject_overlaps((AS3_AS((void *)ObjectOrGroup, FlxTilemap)), (FlxBasic *)self, InScreenSpace, Camera);
	}
	object = AS3_AS((void *)ObjectOrGroup, FlxObject);
	if (!InScreenSpace) {
		return ((((((AS3_NN(FlxObject *, object)->x + AS3_NN(FlxObject *, object)->width) > self->x)) && ((AS3_NN(FlxObject *, object)->x < (self->x + self->width)))) && (((AS3_NN(FlxObject *, object)->y + AS3_NN(FlxObject *, object)->height) > self->y))) && ((AS3_NN(FlxObject *, object)->y < (self->y + self->height))));
	}
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	objectScreenPos = FlxObject_getScreenXY((FlxObject *)object, NULL, Camera);
	FlxObject_getScreenXY((FlxObject *)self, self->_point, Camera);
	return ((((((AS3_NN(FlxPoint *, objectScreenPos)->x + AS3_NN(FlxObject *, object)->width) > AS3_NN(FlxPoint *, self->_point)->x)) && ((AS3_NN(FlxPoint *, objectScreenPos)->x < (AS3_NN(FlxPoint *, self->_point)->x + self->width)))) && (((AS3_NN(FlxPoint *, objectScreenPos)->y + AS3_NN(FlxObject *, object)->height) > AS3_NN(FlxPoint *, self->_point)->y))) && ((AS3_NN(FlxPoint *, objectScreenPos)->y < (AS3_NN(FlxPoint *, self->_point)->y + self->height))));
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
bool FlxObject_overlapsAt(FlxObject *self, Number X, Number Y, FlxBasic *ObjectOrGroup, bool InScreenSpace, FlxCamera *Camera)
{
	bool results = false;
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *members = NULL;
	FlxTilemap *tilemap = NULL;
	FlxObject *object = NULL;
	FlxPoint *objectScreenPos = NULL;
	Number _t1;
	Number _t2;
	As3List *_t3;
	uint32_t _t4;
	FlxBasic *_t5;
	Number _t6;
	Number _t7;
	AS3_SELF(self);
	if (as3_is((void *)ObjectOrGroup, &FlxGroup_class)) {
		results = false;
		i = 0;
		members = AS3_NN(FlxGroup *, (AS3_AS((void *)ObjectOrGroup, FlxGroup)))->members;
		while ((int64_t)i < (int64_t)4) {
			if (_t1 = X, _t2 = Y, _t5 = AS3_ITEM_TO(FlxBasic *, (_t3 = members, _t4 = i++, List_get(_t3, (int32_t)(_t4))), (_t3 = members, _t4 = i++, List_getObj(_t3, (int32_t)(_t4))), &FlxBasic_class), V_FlxObject_overlapsAt(self, _t1, _t2, _t5, InScreenSpace, Camera)) {
				results = true;
			}
		}
		return results;
	}
	if (as3_is((void *)ObjectOrGroup, &FlxTilemap_class)) {
		/* Since tilemap's have to be the caller, not the target, to do proper tile-based collisions, */
		/* we redirect the call to the tilemap overlap here. */
		/* However, since this is overlapsAt(), we also have to invent the appropriate position for the tilemap. */
		/* So we calculate the offset between the player and the requested position, and subtract that from the tilemap. */
		tilemap = AS3_AS((void *)ObjectOrGroup, FlxTilemap);
		return V_FlxObject_overlapsAt(tilemap, (AS3_NN(FlxTilemap *, tilemap)->x - ((X - self->x))), (AS3_NN(FlxTilemap *, tilemap)->y - ((Y - self->y))), (FlxBasic *)self, InScreenSpace, Camera);
	}
	object = AS3_AS((void *)ObjectOrGroup, FlxObject);
	if (!InScreenSpace) {
		return ((((((AS3_NN(FlxObject *, object)->x + AS3_NN(FlxObject *, object)->width) > X)) && ((AS3_NN(FlxObject *, object)->x < (X + self->width)))) && (((AS3_NN(FlxObject *, object)->y + AS3_NN(FlxObject *, object)->height) > Y))) && ((AS3_NN(FlxObject *, object)->y < (Y + self->height))));
	}
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	objectScreenPos = FlxObject_getScreenXY((FlxObject *)object, NULL, Camera);
	AS3_NN(FlxPoint *, self->_point)->x = (_t6 = X, (_t6 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->x * AS3_NN(FlxPoint *, self->scrollFactor)->x))));
	/* copied from getScreenXY() */
	AS3_NN(FlxPoint *, self->_point)->y = (_t7 = Y, (_t7 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->y * AS3_NN(FlxPoint *, self->scrollFactor)->y))));
	AS3_NN(FlxPoint *, self->_point)->x += (((AS3_NN(FlxPoint *, self->_point)->x > 0)) ? 0.0000001 : (-0.0000001));
	AS3_NN(FlxPoint *, self->_point)->y += (((AS3_NN(FlxPoint *, self->_point)->y > 0)) ? 0.0000001 : (-0.0000001));
	return ((((((AS3_NN(FlxPoint *, objectScreenPos)->x + AS3_NN(FlxObject *, object)->width) > AS3_NN(FlxPoint *, self->_point)->x)) && ((AS3_NN(FlxPoint *, objectScreenPos)->x < (AS3_NN(FlxPoint *, self->_point)->x + self->width)))) && (((AS3_NN(FlxPoint *, objectScreenPos)->y + AS3_NN(FlxObject *, object)->height) > AS3_NN(FlxPoint *, self->_point)->y))) && ((AS3_NN(FlxPoint *, objectScreenPos)->y < (AS3_NN(FlxPoint *, self->_point)->y + self->height))));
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
bool FlxObject_overlapsPoint(FlxObject *self, FlxPoint *Point, bool InScreenSpace, FlxCamera *Camera)
{
	Number X = NAN;
	Number Y = NAN;
	AS3_SELF(self);
	if (!InScreenSpace) {
		return (((((AS3_NN(FlxPoint *, Point)->x > self->x)) && ((AS3_NN(FlxPoint *, Point)->x < (self->x + self->width)))) && ((AS3_NN(FlxPoint *, Point)->y > self->y))) && ((AS3_NN(FlxPoint *, Point)->y < (self->y + self->height))));
	}
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	X = (AS3_NN(FlxPoint *, Point)->x - AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->x);
	Y = (AS3_NN(FlxPoint *, Point)->y - AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->y);
	FlxObject_getScreenXY((FlxObject *)self, self->_point, Camera);
	return (((((X > AS3_NN(FlxPoint *, self->_point)->x)) && ((X < (AS3_NN(FlxPoint *, self->_point)->x + self->width)))) && ((Y > AS3_NN(FlxPoint *, self->_point)->y))) && ((Y < (AS3_NN(FlxPoint *, self->_point)->y + self->height))));
	return false;
}

/**
 * Check and see if this object is currently on screen.
 *
 * @param	Camera		Specify which game camera you want.  If null getScreenXY() will just grab the first global camera.
 *
 * @return	Whether the object is on screen or not.
 */
bool FlxObject_onScreen(FlxObject *self, FlxCamera *Camera)
{
	AS3_SELF(self);
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	FlxObject_getScreenXY((FlxObject *)self, self->_point, Camera);
	return ((((((AS3_NN(FlxPoint *, self->_point)->x + self->width) > 0)) && ((AS3_NN(FlxPoint *, self->_point)->x < AS3_NN(FlxCamera *, Camera)->width))) && (((AS3_NN(FlxPoint *, self->_point)->y + self->height) > 0))) && ((AS3_NN(FlxPoint *, self->_point)->y < AS3_NN(FlxCamera *, Camera)->height)));
	return false;
}

/**
 * Call this function to figure out the on-screen position of the object.
 *
 * @param	Camera		Specify which game camera you want.  If null getScreenXY() will just grab the first global camera.
 * @param	Point		Takes a <code>FlxPoint</code> object and assigns the post-scrolled X and Y values of this object to it.
 *
 * @return	The <code>Point</code> you passed in, or a new <code>Point</code> if you didn't pass one, containing the screen X and Y position of this object.
 */
FlxPoint *FlxObject_getScreenXY(FlxObject *self, FlxPoint *Point, FlxCamera *Camera)
{
	Number _t1;
	Number _t2;
	AS3_SELF(self);
	if (Point == NULL) {
		Point = FlxPoint_new(0, 0);
	}
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	AS3_NN(FlxPoint *, Point)->x = (_t1 = self->x, (_t1 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->x * AS3_NN(FlxPoint *, self->scrollFactor)->x))));
	AS3_NN(FlxPoint *, Point)->y = (_t2 = self->y, (_t2 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->y * AS3_NN(FlxPoint *, self->scrollFactor)->y))));
	AS3_NN(FlxPoint *, Point)->x += (((AS3_NN(FlxPoint *, Point)->x > 0)) ? 0.0000001 : (-0.0000001));
	AS3_NN(FlxPoint *, Point)->y += (((AS3_NN(FlxPoint *, Point)->y > 0)) ? 0.0000001 : (-0.0000001));
	return Point;
	return NULL;
}

/**
 * Tells this object to flicker, retro-style.
 * Pass a negative value to flicker forever.
 *
 * @param	Duration	How many seconds to flicker for.
 */
void FlxObject_flicker(FlxObject *self, Number Duration)
{
	AS3_SELF(self);
	self->_flickerTimer = Duration;
	if (self->_flickerTimer == 0) {
		self->_flicker = false;
	}
}

/**
 * Check to see if the object is still flickering.
 *
 * @return	Whether the object is flickering or not.
 */
bool FlxObject_get_flickering(FlxObject *self)
{
	AS3_SELF(self);
	return (self->_flickerTimer != 0);
	return false;
}

/**
 * Whether the object collides or not.  For more control over what directions
 * the object will collide from, use collision constants (like LEFT, FLOOR, etc)
 * to set the value of allowCollisions directly.
 */
bool FlxObject_get_solid(FlxObject *self)
{
	AS3_SELF(self);
	return ((int64_t)(((int32_t)(self->allowCollisions) & (int32_t)(FlxObject_ANY))) > (int64_t)FlxObject_NONE);
	return false;
}

/**
 * @private
 */
void FlxObject_set_solid(FlxObject *self, bool Solid)
{
	AS3_SELF(self);
	if (Solid) {
		self->allowCollisions = FlxObject_ANY;
	} else {
		self->allowCollisions = FlxObject_NONE;
	}
}

/**
 * Retrieve the midpoint of this object in world coordinates.
 *
 * @Point	Allows you to pass in an existing <code>FlxPoint</code> object if you're so inclined.  Otherwise a new one is created.
 *
 * @return	A <code>FlxPoint</code> object containing the midpoint of this object in world coordinates.
 */
FlxPoint *FlxObject_getMidpoint(FlxObject *self, FlxPoint *Point)
{
	AS3_SELF(self);
	if (Point == NULL) {
		Point = FlxPoint_new(0, 0);
	}
	AS3_NN(FlxPoint *, Point)->x = (self->x + (self->width * 0.5));
	AS3_NN(FlxPoint *, Point)->y = (self->y + (self->height * 0.5));
	return Point;
	return NULL;
}

/**
 * Handy function for reviving game objects.
 * Resets their existence flags and position.
 *
 * @param	X	The new X position of this object.
 * @param	Y	The new Y position of this object.
 */
void FlxObject_reset(FlxObject *self, Number X, Number Y)
{
	AS3_SELF(self);
	FlxBasic_revive((FlxBasic *)self);
	self->touching = FlxObject_NONE;
	self->wasTouching = FlxObject_NONE;
	self->x = X;
	self->y = Y;
	AS3_NN(FlxPoint *, self->last)->x = self->x;
	AS3_NN(FlxPoint *, self->last)->y = self->y;
	AS3_NN(FlxPoint *, self->velocity)->x = 0;
	AS3_NN(FlxPoint *, self->velocity)->y = 0;
}

/**
 * Handy function for checking if this object is touching a particular surface.
 * For slightly better performance you can just &amp; the value directly into <code>touching</code>.
 * However, this method is good for readability and accessibility.
 *
 * @param	Direction	Any of the collision flags (e.g. LEFT, FLOOR, etc).
 *
 * @return	Whether the object is touching an object in (any of) the specified direction(s) this frame.
 */
bool FlxObject_isTouching(FlxObject *self, uint32_t Direction)
{
	AS3_SELF(self);
	return ((int64_t)(((int32_t)(self->touching) & (int32_t)(Direction))) > (int64_t)FlxObject_NONE);
	return false;
}

/**
 * Handy function for checking if this object is just landed on a particular surface.
 *
 * @param	Direction	Any of the collision flags (e.g. LEFT, FLOOR, etc).
 *
 * @return	Whether the object just landed on (any of) the specified surface(s) this frame.
 */
bool FlxObject_justTouched(FlxObject *self, uint32_t Direction)
{
	AS3_SELF(self);
	return ((((int64_t)(((int32_t)(self->touching) & (int32_t)(Direction))) > (int64_t)FlxObject_NONE)) && (((int64_t)(((int32_t)(self->wasTouching) & (int32_t)(Direction))) <= (int64_t)FlxObject_NONE)));
	return false;
}

/**
 * Reduces the "health" variable of this sprite by the amount specified in Damage.
 * Calls kill() if health drops to or below zero.
 *
 * @param	Damage		How much health to take away (use a negative number to give a health bonus).
 */
void FlxObject_hurt(FlxObject *self, Number Damage)
{
	AS3_SELF(self);
	self->health = (self->health - Damage);
	if (self->health <= 0) {
		V_FlxBasic_kill(self);
	}
}

/**
 * The main collision resolution function in flixel.
 *
 * @param	Object1 	Any <code>FlxObject</code>.
 * @param	Object2		Any other <code>FlxObject</code>.
 *
 * @return	Whether the objects in fact touched and were separated.
 */
bool FlxObject_separate(FlxObject *Object1, FlxObject *Object2)
{
	bool separatedX = false;
	bool separatedY = false;
	separatedX = FlxObject_separateX(Object1, Object2);
	separatedY = FlxObject_separateY(Object1, Object2);
	return (separatedX || separatedY);
	return false;
}

/**
 * The X-axis component of the object separation process.
 *
 * @param	Object1 	Any <code>FlxObject</code>.
 * @param	Object2		Any other <code>FlxObject</code>.
 *
 * @return	Whether the objects in fact touched and were separated along the X axis.
 */
bool FlxObject_separateX(FlxObject *Object1, FlxObject *Object2)
{
	bool obj1immovable = false;
	bool obj2immovable = false;
	Number overlap = NAN;
	Number obj1delta = NAN;
	Number obj2delta = NAN;
	Number obj1deltaAbs = NAN;
	Number obj2deltaAbs = NAN;
	FlxRect *obj1rect = NULL;
	FlxRect *obj2rect = NULL;
	Number maxOverlap = NAN;
	Number obj1v = NAN;
	Number obj2v = NAN;
	Number obj1velocity = NAN;
	Number obj2velocity = NAN;
	Number average = NAN;
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	/* can't separate two immovable objects */
	obj1immovable = AS3_NN(FlxObject *, Object1)->immovable;
	obj2immovable = AS3_NN(FlxObject *, Object2)->immovable;
	if (obj1immovable && obj2immovable) {
		return false;
	}
	/* If one of the objects is a tilemap, just pass it off. */
	if (as3_is((void *)Object1, &FlxTilemap_class)) {
		return FlxTilemap_overlapsWithCallback((FlxTilemap *)(AS3_AS((void *)Object1, FlxTilemap)), Object2, any_fn(NULL, (void *)FlxObject_separateX), false, NULL);
	}
	if (as3_is((void *)Object2, &FlxTilemap_class)) {
		return FlxTilemap_overlapsWithCallback((FlxTilemap *)(AS3_AS((void *)Object2, FlxTilemap)), Object1, any_fn(NULL, (void *)FlxObject_separateX), true, NULL);
	}
	/* First, get the two object deltas */
	overlap = 0;
	obj1delta = (AS3_NN(FlxObject *, Object1)->x - AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object1)->last)->x);
	obj2delta = (AS3_NN(FlxObject *, Object2)->x - AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object2)->last)->x);
	if (obj1delta != obj2delta) {
		/* Check if the X hulls actually overlap */
		obj1deltaAbs = (((obj1delta > 0)) ? obj1delta : (-obj1delta));
		obj2deltaAbs = (((obj2delta > 0)) ? obj2delta : (-obj2delta));
		obj1rect = FlxRect_new((AS3_NN(FlxObject *, Object1)->x - ((((obj1delta > 0)) ? obj1delta : 0))), AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object1)->last)->y, (AS3_NN(FlxObject *, Object1)->width + ((((obj1delta > 0)) ? obj1delta : (-obj1delta)))), AS3_NN(FlxObject *, Object1)->height);
		obj2rect = FlxRect_new((AS3_NN(FlxObject *, Object2)->x - ((((obj2delta > 0)) ? obj2delta : 0))), AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object2)->last)->y, (AS3_NN(FlxObject *, Object2)->width + ((((obj2delta > 0)) ? obj2delta : (-obj2delta)))), AS3_NN(FlxObject *, Object2)->height);
		if ((((((AS3_NN(FlxRect *, obj1rect)->x + AS3_NN(FlxRect *, obj1rect)->width) > AS3_NN(FlxRect *, obj2rect)->x)) && ((AS3_NN(FlxRect *, obj1rect)->x < (AS3_NN(FlxRect *, obj2rect)->x + AS3_NN(FlxRect *, obj2rect)->width)))) && (((AS3_NN(FlxRect *, obj1rect)->y + AS3_NN(FlxRect *, obj1rect)->height) > AS3_NN(FlxRect *, obj2rect)->y))) && ((AS3_NN(FlxRect *, obj1rect)->y < (AS3_NN(FlxRect *, obj2rect)->y + AS3_NN(FlxRect *, obj2rect)->height)))) {
			maxOverlap = ((obj1deltaAbs + obj2deltaAbs) + FlxObject_OVERLAP_BIAS);
			/* If they did overlap (and can), figure out by how much and flip the corresponding flags */
			if (obj1delta > obj2delta) {
				overlap = ((AS3_NN(FlxObject *, Object1)->x + AS3_NN(FlxObject *, Object1)->width) - AS3_NN(FlxObject *, Object2)->x);
				if ((((overlap > maxOverlap)) || !((((int32_t)(AS3_NN(FlxObject *, Object1)->allowCollisions) & (int32_t)(FlxObject_RIGHT))) != 0)) || !((((int32_t)(AS3_NN(FlxObject *, Object2)->allowCollisions) & (int32_t)(FlxObject_LEFT))) != 0)) {
					overlap = 0;
				} else {
					_t1 = ((int32_t)(AS3_NN(FlxObject *, Object1)->touching) | (int32_t)(FlxObject_RIGHT)), AS3_NN(FlxObject *, Object1)->touching = AS3_UINT(_t1), _t1;
					_t2 = ((int32_t)(AS3_NN(FlxObject *, Object2)->touching) | (int32_t)(FlxObject_LEFT)), AS3_NN(FlxObject *, Object2)->touching = AS3_UINT(_t2), _t2;
				}
			} else if (obj1delta < obj2delta) {
				overlap = ((AS3_NN(FlxObject *, Object1)->x - AS3_NN(FlxObject *, Object2)->width) - AS3_NN(FlxObject *, Object2)->x);
				if (((((-overlap) > maxOverlap)) || !((((int32_t)(AS3_NN(FlxObject *, Object1)->allowCollisions) & (int32_t)(FlxObject_LEFT))) != 0)) || !((((int32_t)(AS3_NN(FlxObject *, Object2)->allowCollisions) & (int32_t)(FlxObject_RIGHT))) != 0)) {
					overlap = 0;
				} else {
					_t3 = ((int32_t)(AS3_NN(FlxObject *, Object1)->touching) | (int32_t)(FlxObject_LEFT)), AS3_NN(FlxObject *, Object1)->touching = AS3_UINT(_t3), _t3;
					_t4 = ((int32_t)(AS3_NN(FlxObject *, Object2)->touching) | (int32_t)(FlxObject_RIGHT)), AS3_NN(FlxObject *, Object2)->touching = AS3_UINT(_t4), _t4;
				}
			}
		}
	}
	/* Then adjust their positions and velocities accordingly (if there was any overlap) */
	if (overlap != 0) {
		obj1v = AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object1)->velocity)->x;
		obj2v = AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object2)->velocity)->x;
		if (!obj1immovable && !obj2immovable) {
			overlap *= 0.5;
			AS3_NN(FlxObject *, Object1)->x = (AS3_NN(FlxObject *, Object1)->x - overlap);
			AS3_NN(FlxObject *, Object2)->x += overlap;
			obj1velocity = (Math_sqrt(((Number)(((obj2v * obj2v) * AS3_NN(FlxObject *, Object2)->mass)) / (AS3_NN(FlxObject *, Object1)->mass))) * ((((obj2v > 0)) ? 1 : (-1))));
			obj2velocity = (Math_sqrt(((Number)(((obj1v * obj1v) * AS3_NN(FlxObject *, Object1)->mass)) / (AS3_NN(FlxObject *, Object2)->mass))) * ((((obj1v > 0)) ? 1 : (-1))));
			average = (((obj1velocity + obj2velocity)) * 0.5);
			obj1velocity -= average;
			obj2velocity -= average;
			AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object1)->velocity)->x = (average + (obj1velocity * AS3_NN(FlxObject *, Object1)->elasticity));
			AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object2)->velocity)->x = (average + (obj2velocity * AS3_NN(FlxObject *, Object2)->elasticity));
		} else if (!obj1immovable) {
			AS3_NN(FlxObject *, Object1)->x = (AS3_NN(FlxObject *, Object1)->x - overlap);
			AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object1)->velocity)->x = (obj2v - (obj1v * AS3_NN(FlxObject *, Object1)->elasticity));
		} else if (!obj2immovable) {
			AS3_NN(FlxObject *, Object2)->x += overlap;
			AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object2)->velocity)->x = (obj1v - (obj2v * AS3_NN(FlxObject *, Object2)->elasticity));
		}
		return true;
	} else {
		return false;
	}
	return false;
}

/**
 * The Y-axis component of the object separation process.
 *
 * @param	Object1 	Any <code>FlxObject</code>.
 * @param	Object2		Any other <code>FlxObject</code>.
 *
 * @return	Whether the objects in fact touched and were separated along the Y axis.
 */
bool FlxObject_separateY(FlxObject *Object1, FlxObject *Object2)
{
	bool obj1immovable = false;
	bool obj2immovable = false;
	Number overlap = NAN;
	Number obj1delta = NAN;
	Number obj2delta = NAN;
	Number obj1deltaAbs = NAN;
	Number obj2deltaAbs = NAN;
	FlxRect *obj1rect = NULL;
	FlxRect *obj2rect = NULL;
	Number maxOverlap = NAN;
	Number obj1v = NAN;
	Number obj2v = NAN;
	Number obj1velocity = NAN;
	Number obj2velocity = NAN;
	Number average = NAN;
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	/* can't separate two immovable objects */
	obj1immovable = AS3_NN(FlxObject *, Object1)->immovable;
	obj2immovable = AS3_NN(FlxObject *, Object2)->immovable;
	if (obj1immovable && obj2immovable) {
		return false;
	}
	/* If one of the objects is a tilemap, just pass it off. */
	if (as3_is((void *)Object1, &FlxTilemap_class)) {
		return FlxTilemap_overlapsWithCallback((FlxTilemap *)(AS3_AS((void *)Object1, FlxTilemap)), Object2, any_fn(NULL, (void *)FlxObject_separateY), false, NULL);
	}
	if (as3_is((void *)Object2, &FlxTilemap_class)) {
		return FlxTilemap_overlapsWithCallback((FlxTilemap *)(AS3_AS((void *)Object2, FlxTilemap)), Object1, any_fn(NULL, (void *)FlxObject_separateY), true, NULL);
	}
	/* First, get the two object deltas */
	overlap = 0;
	obj1delta = (AS3_NN(FlxObject *, Object1)->y - AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object1)->last)->y);
	obj2delta = (AS3_NN(FlxObject *, Object2)->y - AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object2)->last)->y);
	if (obj1delta != obj2delta) {
		/* Check if the Y hulls actually overlap */
		obj1deltaAbs = (((obj1delta > 0)) ? obj1delta : (-obj1delta));
		obj2deltaAbs = (((obj2delta > 0)) ? obj2delta : (-obj2delta));
		obj1rect = FlxRect_new(AS3_NN(FlxObject *, Object1)->x, (AS3_NN(FlxObject *, Object1)->y - ((((obj1delta > 0)) ? obj1delta : 0))), AS3_NN(FlxObject *, Object1)->width, (AS3_NN(FlxObject *, Object1)->height + obj1deltaAbs));
		obj2rect = FlxRect_new(AS3_NN(FlxObject *, Object2)->x, (AS3_NN(FlxObject *, Object2)->y - ((((obj2delta > 0)) ? obj2delta : 0))), AS3_NN(FlxObject *, Object2)->width, (AS3_NN(FlxObject *, Object2)->height + obj2deltaAbs));
		if ((((((AS3_NN(FlxRect *, obj1rect)->x + AS3_NN(FlxRect *, obj1rect)->width) > AS3_NN(FlxRect *, obj2rect)->x)) && ((AS3_NN(FlxRect *, obj1rect)->x < (AS3_NN(FlxRect *, obj2rect)->x + AS3_NN(FlxRect *, obj2rect)->width)))) && (((AS3_NN(FlxRect *, obj1rect)->y + AS3_NN(FlxRect *, obj1rect)->height) > AS3_NN(FlxRect *, obj2rect)->y))) && ((AS3_NN(FlxRect *, obj1rect)->y < (AS3_NN(FlxRect *, obj2rect)->y + AS3_NN(FlxRect *, obj2rect)->height)))) {
			maxOverlap = ((obj1deltaAbs + obj2deltaAbs) + FlxObject_OVERLAP_BIAS);
			/* If they did overlap (and can), figure out by how much and flip the corresponding flags */
			if (obj1delta > obj2delta) {
				overlap = ((AS3_NN(FlxObject *, Object1)->y + AS3_NN(FlxObject *, Object1)->height) - AS3_NN(FlxObject *, Object2)->y);
				if ((((overlap > maxOverlap)) || !((((int32_t)(AS3_NN(FlxObject *, Object1)->allowCollisions) & (int32_t)(FlxObject_DOWN))) != 0)) || !((((int32_t)(AS3_NN(FlxObject *, Object2)->allowCollisions) & (int32_t)(FlxObject_UP))) != 0)) {
					overlap = 0;
				} else {
					_t1 = ((int32_t)(AS3_NN(FlxObject *, Object1)->touching) | (int32_t)(FlxObject_DOWN)), AS3_NN(FlxObject *, Object1)->touching = AS3_UINT(_t1), _t1;
					_t2 = ((int32_t)(AS3_NN(FlxObject *, Object2)->touching) | (int32_t)(FlxObject_UP)), AS3_NN(FlxObject *, Object2)->touching = AS3_UINT(_t2), _t2;
				}
			} else if (obj1delta < obj2delta) {
				overlap = ((AS3_NN(FlxObject *, Object1)->y - AS3_NN(FlxObject *, Object2)->height) - AS3_NN(FlxObject *, Object2)->y);
				if (((((-overlap) > maxOverlap)) || !((((int32_t)(AS3_NN(FlxObject *, Object1)->allowCollisions) & (int32_t)(FlxObject_UP))) != 0)) || !((((int32_t)(AS3_NN(FlxObject *, Object2)->allowCollisions) & (int32_t)(FlxObject_DOWN))) != 0)) {
					overlap = 0;
				} else {
					_t3 = ((int32_t)(AS3_NN(FlxObject *, Object1)->touching) | (int32_t)(FlxObject_UP)), AS3_NN(FlxObject *, Object1)->touching = AS3_UINT(_t3), _t3;
					_t4 = ((int32_t)(AS3_NN(FlxObject *, Object2)->touching) | (int32_t)(FlxObject_DOWN)), AS3_NN(FlxObject *, Object2)->touching = AS3_UINT(_t4), _t4;
				}
			}
		}
	}
	/* Then adjust their positions and velocities accordingly (if there was any overlap) */
	if (overlap != 0) {
		obj1v = AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object1)->velocity)->y;
		obj2v = AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object2)->velocity)->y;
		if (!obj1immovable && !obj2immovable) {
			overlap *= 0.5;
			AS3_NN(FlxObject *, Object1)->y = (AS3_NN(FlxObject *, Object1)->y - overlap);
			AS3_NN(FlxObject *, Object2)->y += overlap;
			obj1velocity = (Math_sqrt(((Number)(((obj2v * obj2v) * AS3_NN(FlxObject *, Object2)->mass)) / (AS3_NN(FlxObject *, Object1)->mass))) * ((((obj2v > 0)) ? 1 : (-1))));
			obj2velocity = (Math_sqrt(((Number)(((obj1v * obj1v) * AS3_NN(FlxObject *, Object1)->mass)) / (AS3_NN(FlxObject *, Object2)->mass))) * ((((obj1v > 0)) ? 1 : (-1))));
			average = (((obj1velocity + obj2velocity)) * 0.5);
			obj1velocity -= average;
			obj2velocity -= average;
			AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object1)->velocity)->y = (average + (obj1velocity * AS3_NN(FlxObject *, Object1)->elasticity));
			AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object2)->velocity)->y = (average + (obj2velocity * AS3_NN(FlxObject *, Object2)->elasticity));
		} else if (!obj1immovable) {
			AS3_NN(FlxObject *, Object1)->y = (AS3_NN(FlxObject *, Object1)->y - overlap);
			AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object1)->velocity)->y = (obj2v - (obj1v * AS3_NN(FlxObject *, Object1)->elasticity));
			/* This is special case code that handles cases like horizontal moving platforms you can ride */
			if ((AS3_NN(FlxObject *, Object2)->active && AS3_NN(FlxObject *, Object2)->moves) && ((obj1delta > obj2delta))) {
				AS3_NN(FlxObject *, Object1)->x += (AS3_NN(FlxObject *, Object2)->x - AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object2)->last)->x);
			}
		} else if (!obj2immovable) {
			AS3_NN(FlxObject *, Object2)->y += overlap;
			AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object2)->velocity)->y = (obj1v - (obj2v * AS3_NN(FlxObject *, Object2)->elasticity));
			/* This is special case code that handles cases like horizontal moving platforms you can ride */
			if ((AS3_NN(FlxObject *, Object1)->active && AS3_NN(FlxObject *, Object1)->moves) && ((obj1delta < obj2delta))) {
				AS3_NN(FlxObject *, Object2)->x += (AS3_NN(FlxObject *, Object1)->x - AS3_NN(FlxPoint *, AS3_NN(FlxObject *, Object1)->last)->x);
			}
		}
		return true;
	} else {
		return false;
	}
	return false;
}

bool FlxObject_inited;
void FlxObject_static_init(void)
{
	if (FlxObject_inited)
		return;
	FlxObject_inited = true;
	FlxObject_LEFT = AS3_UINT(0x0001);
	FlxObject_RIGHT = AS3_UINT(0x0010);
	FlxObject_UP = AS3_UINT(0x0100);
	FlxObject_DOWN = AS3_UINT(0x1000);
	FlxObject_CEILING = FlxObject_UP;
	FlxObject_FLOOR = FlxObject_DOWN;
	FlxObject_WALL = AS3_UINT(((int32_t)(FlxObject_LEFT) | (int32_t)(FlxObject_RIGHT)));
	FlxObject_ANY = AS3_UINT(((((int32_t)(FlxObject_LEFT) | (int32_t)(FlxObject_RIGHT)) | (int32_t)(FlxObject_UP)) | (int32_t)(FlxObject_DOWN)));
	FlxObject_PATH_FORWARD = AS3_UINT(0x000000);
	FlxObject_PATH_BACKWARD = AS3_UINT(0x000001);
	FlxObject_PATH_LOOP_FORWARD = AS3_UINT(0x000010);
	FlxObject_PATH_LOOP_BACKWARD = AS3_UINT(0x000100);
	FlxObject_PATH_YOYO = AS3_UINT(0x001000);
	FlxObject_PATH_HORIZONTAL_ONLY = AS3_UINT(0x010000);
	FlxObject_PATH_VERTICAL_ONLY = AS3_UINT(0x100000);
	FlxObject__pZero = FlxPoint_new(0, 0);
}
