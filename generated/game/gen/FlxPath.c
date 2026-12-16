/* org/flixel/FlxPath.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef FlxPath_gcRefs[] = {
	{(uint16_t)offsetof(FlxPath, nodes), 0},
	{(uint16_t)offsetof(FlxPath, debugScrollFactor), 0},
	{(uint16_t)offsetof(FlxPath, _point), 0},
};
const As3Class FlxPath_class = {
	"FlxPath", NULL, NULL,
	.gcRefs = FlxPath_gcRefs,
	.gcRefCount = 3,
};

FlxPath *FlxPath_new(As3List *Nodes)
{
	FlxPath *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxPath_class;
	FlxPath_ctor(self, Nodes);
	return self;
}

/**
 * Instantiate a new path object.
 *
 * @param	Nodes	Optional, can specify all the points for the path up front if you want.
 */
void FlxPath_ctor(FlxPath *self, As3List *Nodes)
{
	DebugPathDisplay *debugPathDisplay = NULL;
	if (Nodes == NULL) {
		AS3_STORE_FIELD(As3List *, self, self->nodes, List_new());
	} else {
		AS3_STORE_FIELD(As3List *, self, self->nodes, Nodes);
	}
	AS3_STORE_FIELD(FlxPoint *, self, self->_point, FlxPoint_new(0, 0));
	AS3_STORE_FIELD(FlxPoint *, self, self->debugScrollFactor, FlxPoint_new(1.0, 1.0));
	self->debugColor = AS3_UINT(0xffffff);
	self->ignoreDrawDebug = false;
	debugPathDisplay = FlxPath_get_manager();
	if (debugPathDisplay != NULL) {
		DebugPathDisplay_add((DebugPathDisplay *)debugPathDisplay, self);
	}
}

/**
 * Clean up memory.
 */
void FlxPath_destroy(FlxPath *self)
{
	DebugPathDisplay *debugPathDisplay = NULL;
	AS3_SELF(self);
	debugPathDisplay = FlxPath_get_manager();
	if (debugPathDisplay != NULL) {
		DebugPathDisplay_remove((DebugPathDisplay *)debugPathDisplay, self);
	}
	AS3_STORE_FIELD(FlxPoint *, self, self->debugScrollFactor, NULL);
	AS3_STORE_FIELD(FlxPoint *, self, self->_point, NULL);
	AS3_STORE_FIELD(As3List *, self, self->nodes, NULL);
}

/**
 * Add a new node to the end of the path at the specified location.
 *
 * @param	X	X position of the new path point in world coordinates.
 * @param	Y	Y position of the new path point in world coordinates.
 */
void FlxPath_add(FlxPath *self, Number X, Number Y)
{
	AS3_SELF(self);
	List_push(AS3_NN(As3List *, self->nodes), any_obj(FlxPoint_new(X, Y)));
}

/**
 * Add a new node to the path at the specified location and index within the path.
 *
 * @param	X		X position of the new path point in world coordinates.
 * @param	Y		Y position of the new path point in world coordinates.
 * @param	Index	Where within the list of path nodes to insert this new point.
 */
void FlxPath_addAt(FlxPath *self, Number X, Number Y, uint32_t Index)
{
	AS3_SELF(self);
	if (Index > AS3_NN(As3List *, self->nodes)->length) {
		Index = AS3_NN(As3List *, self->nodes)->length;
	}
	List_spliceDrop(AS3_NN(As3List *, self->nodes), (int32_t)(Index), 0, LIST(any_obj(FlxPoint_new(X, Y))));
}

/**
 * Sometimes its easier or faster to just pass a point object instead of separate X and Y coordinates.
 * This also gives you the option of not creating a new node but actually adding that specific
 * <code>FlxPoint</code> object to the path.  This allows you to do neat things, like dynamic paths.
 *
 * @param	Node			The point in world coordinates you want to add to the path.
 * @param	AsReference		Whether to add the point as a reference, or to create a new point with the specified values.
 */
void FlxPath_addPoint(FlxPath *self, FlxPoint *Node, bool AsReference)
{
	AS3_SELF(self);
	if (AsReference) {
		List_push(AS3_NN(As3List *, self->nodes), any_obj(Node));
	} else {
		List_push(AS3_NN(As3List *, self->nodes), any_obj(FlxPoint_new(AS3_NN(FlxPoint *, Node)->x, AS3_NN(FlxPoint *, Node)->y)));
	}
}

/**
 * Sometimes its easier or faster to just pass a point object instead of separate X and Y coordinates.
 * This also gives you the option of not creating a new node but actually adding that specific
 * <code>FlxPoint</code> object to the path.  This allows you to do neat things, like dynamic paths.
 *
 * @param	Node			The point in world coordinates you want to add to the path.
 * @param	Index			Where within the list of path nodes to insert this new point.
 * @param	AsReference		Whether to add the point as a reference, or to create a new point with the specified values.
 */
void FlxPath_addPointAt(FlxPath *self, FlxPoint *Node, uint32_t Index, bool AsReference)
{
	AS3_SELF(self);
	if (Index > AS3_NN(As3List *, self->nodes)->length) {
		Index = AS3_NN(As3List *, self->nodes)->length;
	}
	if (AsReference) {
		List_spliceDrop(AS3_NN(As3List *, self->nodes), (int32_t)(Index), 0, LIST(any_obj(Node)));
	} else {
		List_spliceDrop(AS3_NN(As3List *, self->nodes), (int32_t)(Index), 0, LIST(any_obj(FlxPoint_new(AS3_NN(FlxPoint *, Node)->x, AS3_NN(FlxPoint *, Node)->y))));
	}
}

/**
 * Remove a node from the path.
 * NOTE: only works with points added by reference or with references from <code>nodes</code> itself!
 *
 * @param	Node	The point object you want to remove from the path.
 *
 * @return	The node that was excised.  Returns null if the node was not found.
 */
FlxPoint *FlxPath_remove(FlxPath *self, FlxPoint *Node)
{
	int32_t index_ = 0;
	AS3_SELF(self);
	index_ = List_indexOf(AS3_NN(As3List *, self->nodes), any_obj(Node));
	if (index_ >= 0) {
		return AS3_ITEM_TO(FlxPoint *, List_get(List_splice(AS3_NN(As3List *, self->nodes), index_, 1, NULL), 0), List_getObj(List_splice(AS3_NN(As3List *, self->nodes), index_, 1, NULL), 0), &FlxPoint_class);
	} else {
		return NULL;
	}
	return NULL;
}

/**
 * Remove a node from the path using the specified position in the list of path nodes.
 *
 * @param	Index	Where within the list of path nodes you want to remove a node.
 *
 * @return	The node that was excised.  Returns null if there were no nodes in the path.
 */
FlxPoint *FlxPath_removeAt(FlxPath *self, uint32_t Index)
{
	AS3_SELF(self);
	if ((int64_t)(AS3_NN(As3List *, self->nodes)->length) <= (int64_t)0) {
		return NULL;
	}
	if (Index >= AS3_NN(As3List *, self->nodes)->length) {
		Index = (uint32_t)(((int64_t)(AS3_NN(As3List *, self->nodes)->length) - 1));
	}
	return AS3_ITEM_TO(FlxPoint *, List_get(List_splice(AS3_NN(As3List *, self->nodes), (int32_t)(Index), 1, NULL), 0), List_getObj(List_splice(AS3_NN(As3List *, self->nodes), (int32_t)(Index), 1, NULL), 0), &FlxPoint_class);
	return NULL;
}

/**
 * Get the first node in the list.
 *
 * @return	The first node in the path.
 */
FlxPoint *FlxPath_head(FlxPath *self)
{
	AS3_SELF(self);
	if ((int64_t)(AS3_NN(As3List *, self->nodes)->length) > (int64_t)0) {
		return AS3_ITEM_TO(FlxPoint *, List_get(self->nodes, 0), List_getObj(self->nodes, 0), &FlxPoint_class);
	}
	return NULL;
	return NULL;
}

/**
 * Get the last node in the list.
 *
 * @return	The last node in the path.
 */
FlxPoint *FlxPath_tail(FlxPath *self)
{
	AS3_SELF(self);
	if ((int64_t)(AS3_NN(As3List *, self->nodes)->length) > (int64_t)0) {
		return AS3_ITEM_TO(FlxPoint *, List_get(self->nodes, (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, self->nodes)->length) - 1))), List_getObj(self->nodes, (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, self->nodes)->length) - 1))), &FlxPoint_class);
	}
	return NULL;
	return NULL;
}

/**
 * While this doesn't override <code>FlxBasic.drawDebug()</code>, the behavior is very similar.
 * Based on this path data, it draws a simple lines-and-boxes representation of the path
 * if the visual debug mode was toggled in the debugger overlay.  You can use <code>debugColor</code>
 * and <code>debugScrollFactor</code> to control the path's appearance.
 *
 * @param	Camera		The camera object the path will draw to.
 */
void FlxPath_drawDebug(FlxPath *self, FlxCamera *Camera)
{
	Graphics *gfx = NULL;
	FlxPoint *node = NULL;
	FlxPoint *nextNode = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	uint32_t nodeSize = 0;
	uint32_t nodeColor = 0;
	Number linealpha = NAN;
	FlxPoint *_t1;
	Number _t2;
	FlxPoint *_t3;
	Number _t4;
	FlxPoint *_t5;
	FlxPoint *_t6;
	FlxPoint *_t7;
	Number _t8;
	FlxPoint *_t9;
	Number _t10;
	FlxPoint *_t11;
	FlxPoint *_t12;
	BitmapData *_t13;
	Matrix *_t14;
	AS3_SELF(self);
	if ((int64_t)(AS3_NN(As3List *, self->nodes)->length) <= (int64_t)0) {
		return;
	}
	if (Camera == NULL) {
		Camera = FlxG_camera;
	}
	/* Set up our global flash graphics object to draw out the path */
	gfx = FlxG_flashGfx;
	Graphics_clear((Graphics *)gfx);
	/* Then fill up the object with node and path graphics */
	i = 0;
	l = AS3_NN(As3List *, self->nodes)->length;
	while (i < l) {
		/* get a reference to the current node */
		node = AS3_AS(any_to_inst(List_get(self->nodes, (int32_t)(i))), FlxPoint);
		/* find the screen position of the node on this camera */
		_t1 = self->_point, AS3_NN(FlxPoint *, _t1)->x = (_t2 = AS3_NN(FlxPoint *, node)->x, (_t2 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->x * AS3_NN(FlxPoint *, self->debugScrollFactor)->x))));
		/* copied from getScreenXY() */
		_t3 = self->_point, AS3_NN(FlxPoint *, _t3)->y = (_t4 = AS3_NN(FlxPoint *, node)->y, (_t4 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->y * AS3_NN(FlxPoint *, self->debugScrollFactor)->y))));
		_t5 = self->_point, AS3_NN(FlxPoint *, _t5)->x = AS3_INT((AS3_NN(FlxPoint *, self->_point)->x + ((((AS3_NN(FlxPoint *, self->_point)->x > 0)) ? 0.0000001 : (-0.0000001)))));
		_t6 = self->_point, AS3_NN(FlxPoint *, _t6)->y = AS3_INT((AS3_NN(FlxPoint *, self->_point)->y + ((((AS3_NN(FlxPoint *, self->_point)->y > 0)) ? 0.0000001 : (-0.0000001)))));
		/* decide what color this node should be */
		nodeSize = 2;
		if ((((int64_t)i == (int64_t)0)) || (((int64_t)i == (int64_t)((int64_t)l - 1)))) {
			nodeSize = AS3_UINT(((Number)nodeSize * 2));
		}
		nodeColor = self->debugColor;
		if ((int64_t)l > (int64_t)1) {
			if ((int64_t)i == (int64_t)0) {
				nodeColor = FlxG_GREEN;
			} else if ((int64_t)i == (int64_t)((int64_t)l - 1)) {
				nodeColor = FlxG_RED;
			}
		}
		/* draw a box for the node */
		Graphics_beginFill((Graphics *)gfx, nodeColor, 0.5);
		Graphics_lineStyle((Graphics *)gfx, NAN, 0, 1, false, "normal", NULL, NULL, 3);
		Graphics_drawRect((Graphics *)gfx, (AS3_NN(FlxPoint *, self->_point)->x - (nodeSize * 0.5)), (AS3_NN(FlxPoint *, self->_point)->y - (nodeSize * 0.5)), (Number)(nodeSize), (Number)(nodeSize));
		Graphics_endFill((Graphics *)gfx);
		/* then find the next node in the path */
		linealpha = 0.3;
		if ((int64_t)i < (int64_t)((int64_t)l - 1)) {
			nextNode = AS3_ITEM_TO(FlxPoint *, List_get(self->nodes, (int32_t)(uint32_t)(((int64_t)i + 1))), List_getObj(self->nodes, (int32_t)(uint32_t)(((int64_t)i + 1))), &FlxPoint_class);
		} else {
			nextNode = AS3_ITEM_TO(FlxPoint *, List_get(self->nodes, 0), List_getObj(self->nodes, 0), &FlxPoint_class);
			linealpha = 0.15;
		}
		/* then draw a line to the next node */
		Graphics_moveTo((Graphics *)gfx, AS3_NN(FlxPoint *, self->_point)->x, AS3_NN(FlxPoint *, self->_point)->y);
		Graphics_lineStyle((Graphics *)gfx, 1, self->debugColor, linealpha, false, "normal", NULL, NULL, 3);
		_t7 = self->_point, AS3_NN(FlxPoint *, _t7)->x = (_t8 = AS3_NN(FlxPoint *, nextNode)->x, (_t8 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->x * AS3_NN(FlxPoint *, self->debugScrollFactor)->x))));
		/* copied from getScreenXY() */
		_t9 = self->_point, AS3_NN(FlxPoint *, _t9)->y = (_t10 = AS3_NN(FlxPoint *, nextNode)->y, (_t10 - AS3_INT((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, Camera)->scroll)->y * AS3_NN(FlxPoint *, self->debugScrollFactor)->y))));
		_t11 = self->_point, AS3_NN(FlxPoint *, _t11)->x = AS3_INT((AS3_NN(FlxPoint *, self->_point)->x + ((((AS3_NN(FlxPoint *, self->_point)->x > 0)) ? 0.0000001 : (-0.0000001)))));
		_t12 = self->_point, AS3_NN(FlxPoint *, _t12)->y = AS3_INT((AS3_NN(FlxPoint *, self->_point)->y + ((((AS3_NN(FlxPoint *, self->_point)->y > 0)) ? 0.0000001 : (-0.0000001)))));
		Graphics_lineTo((Graphics *)gfx, AS3_NN(FlxPoint *, self->_point)->x, AS3_NN(FlxPoint *, self->_point)->y);
		i++;
	}
	/* then stamp the path down onto the game buffer */
	_t13 = AS3_NN(FlxCamera *, Camera)->buffer, _t14 = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix)), DisplayObject_drawOnto((DisplayObject *)FlxG_flashGfxSprite, _t13, false, _t14, false, as3_copy((ColorTransform[]){{1, 1, 1, 1, 0, 0, 0, 0}}, sizeof(ColorTransform)), NULL, NULL, false);
}

DebugPathDisplay *FlxPath_get_manager(void)
{
	return AS3_AS((void *)FlxG_getPlugin(&DebugPathDisplay_class), DebugPathDisplay);
	return NULL;
}

void FlxPath_static_init(void)
{
}
