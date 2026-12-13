/* org/flixel/system/FlxQuadTree.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

uint32_t FlxQuadTree_A_LIST = 0;
uint32_t FlxQuadTree_B_LIST = 1;
uint32_t FlxQuadTree_divisions;
uint32_t FlxQuadTree__min;
FlxObject *FlxQuadTree__object;
Number FlxQuadTree__objectLeftEdge = NAN;
Number FlxQuadTree__objectTopEdge = NAN;
Number FlxQuadTree__objectRightEdge = NAN;
Number FlxQuadTree__objectBottomEdge = NAN;
uint32_t FlxQuadTree__list;
bool FlxQuadTree__useBothLists;
Any FlxQuadTree__processingCallback = {.tag = ANY_T_NULL};
Any FlxQuadTree__notifyCallback = {.tag = ANY_T_NULL};
FlxList *FlxQuadTree__iterator;
Number FlxQuadTree__objectHullX = NAN;
Number FlxQuadTree__objectHullY = NAN;
Number FlxQuadTree__objectHullWidth = NAN;
Number FlxQuadTree__objectHullHeight = NAN;
Number FlxQuadTree__checkObjectHullX = NAN;
Number FlxQuadTree__checkObjectHullY = NAN;
Number FlxQuadTree__checkObjectHullWidth = NAN;
Number FlxQuadTree__checkObjectHullHeight = NAN;

static const As3GcRef FlxQuadTree_gcRefs[] = {
	{(uint16_t)offsetof(FlxQuadTree, _headA), 0},
	{(uint16_t)offsetof(FlxQuadTree, _tailA), 0},
	{(uint16_t)offsetof(FlxQuadTree, _headB), 0},
	{(uint16_t)offsetof(FlxQuadTree, _tailB), 0},
	{(uint16_t)offsetof(FlxQuadTree, _northWestTree), 0},
	{(uint16_t)offsetof(FlxQuadTree, _northEastTree), 0},
	{(uint16_t)offsetof(FlxQuadTree, _southEastTree), 0},
	{(uint16_t)offsetof(FlxQuadTree, _southWestTree), 0},
};
const As3Class FlxQuadTree_class = {
	"FlxQuadTree", &FlxRect_class, NULL,
	.gcRefs = FlxQuadTree_gcRefs,
	.gcRefCount = 8,
};

FlxQuadTree *FlxQuadTree_new(Number X, Number Y, Number Width, Number Height, FlxQuadTree *Parent)
{
	FlxQuadTree *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxQuadTree_class;
	self->x = NAN;
	self->y = NAN;
	self->width = NAN;
	self->height = NAN;
	self->_leftEdge = NAN;
	self->_rightEdge = NAN;
	self->_topEdge = NAN;
	self->_bottomEdge = NAN;
	self->_halfWidth = NAN;
	self->_halfHeight = NAN;
	self->_midpointX = NAN;
	self->_midpointY = NAN;
	FlxQuadTree_ctor(self, X, Y, Width, Height, Parent);
	return self;
}

/**
 * Instantiate a new Quad Tree node.
 *
 * @param	X			The X-coordinate of the point in space.
 * @param	Y			The Y-coordinate of the point in space.
 * @param	Width		Desired width of this node.
 * @param	Height		Desired height of this node.
 * @param	Parent		The parent branch or node.  Pass null to create a root.
 */
void FlxQuadTree_ctor(FlxQuadTree *self, Number X, Number Y, Number Width, Number Height, FlxQuadTree *Parent)
{
	FlxList *iterator = NULL;
	FlxList *ot = NULL;
	SUPER(FlxRect_ctor((FlxRect *)self, X, Y, Width, Height));
	AS3_STORE_FIELD(FlxList *, self, self->_headA, (AS3_STORE_FIELD(FlxList *, self, self->_tailA, FlxList_new())));
	AS3_STORE_FIELD(FlxList *, self, self->_headB, (AS3_STORE_FIELD(FlxList *, self, self->_tailB, FlxList_new())));
	/* Copy the parent's children (if there are any) */
	if (Parent != NULL) {
		if (AS3_NN(FlxList *, AS3_NN(FlxQuadTree *, Parent)->_headA)->object != NULL) {
			iterator = AS3_NN(FlxQuadTree *, Parent)->_headA;
			while (iterator != NULL) {
				if (AS3_NN(FlxList *, self->_tailA)->object != NULL) {
					ot = self->_tailA;
					AS3_STORE_FIELD(FlxList *, self, self->_tailA, FlxList_new());
					AS3_STORE_FIELD(FlxList *, AS3_NN(FlxList *, ot), AS3_NN(FlxList *, ot)->next, self->_tailA);
				}
				AS3_STORE_WB(FlxObject *, AS3_NN(FlxList *, self->_tailA)->object, AS3_NN(FlxList *, iterator)->object);
				iterator = AS3_NN(FlxList *, iterator)->next;
			}
		}
		if (AS3_NN(FlxList *, AS3_NN(FlxQuadTree *, Parent)->_headB)->object != NULL) {
			iterator = AS3_NN(FlxQuadTree *, Parent)->_headB;
			while (iterator != NULL) {
				if (AS3_NN(FlxList *, self->_tailB)->object != NULL) {
					ot = self->_tailB;
					AS3_STORE_FIELD(FlxList *, self, self->_tailB, FlxList_new());
					AS3_STORE_FIELD(FlxList *, AS3_NN(FlxList *, ot), AS3_NN(FlxList *, ot)->next, self->_tailB);
				}
				AS3_STORE_WB(FlxObject *, AS3_NN(FlxList *, self->_tailB)->object, AS3_NN(FlxList *, iterator)->object);
				iterator = AS3_NN(FlxList *, iterator)->next;
			}
		}
	} else {
		FlxQuadTree__min = AS3_UINT(((Number)((self->width + self->height)) / (((Number)2 * FlxQuadTree_divisions))));
	}
	self->_canSubdivide = (((self->width > FlxQuadTree__min)) || ((self->height > FlxQuadTree__min)));
	/* Set up comparison/sort helpers */
	AS3_STORE_FIELD(FlxQuadTree *, self, self->_northWestTree, NULL);
	AS3_STORE_FIELD(FlxQuadTree *, self, self->_northEastTree, NULL);
	AS3_STORE_FIELD(FlxQuadTree *, self, self->_southEastTree, NULL);
	AS3_STORE_FIELD(FlxQuadTree *, self, self->_southWestTree, NULL);
	self->_leftEdge = self->x;
	self->_rightEdge = (self->x + self->width);
	self->_halfWidth = ((Number)self->width / 2);
	self->_midpointX = (self->_leftEdge + self->_halfWidth);
	self->_topEdge = self->y;
	self->_bottomEdge = (self->y + self->height);
	self->_halfHeight = ((Number)self->height / 2);
	self->_midpointY = (self->_topEdge + self->_halfHeight);
}

/**
 * Clean up memory.
 */
void FlxQuadTree_destroy(FlxQuadTree *self)
{
	AS3_SELF(self);
	FlxList_destroy((FlxList *)self->_headA);
	AS3_STORE_FIELD(FlxList *, self, self->_headA, NULL);
	FlxList_destroy((FlxList *)self->_tailA);
	AS3_STORE_FIELD(FlxList *, self, self->_tailA, NULL);
	FlxList_destroy((FlxList *)self->_headB);
	AS3_STORE_FIELD(FlxList *, self, self->_headB, NULL);
	FlxList_destroy((FlxList *)self->_tailB);
	AS3_STORE_FIELD(FlxList *, self, self->_tailB, NULL);
	if (self->_northWestTree != NULL) {
		FlxQuadTree_destroy((FlxQuadTree *)self->_northWestTree);
	}
	AS3_STORE_FIELD(FlxQuadTree *, self, self->_northWestTree, NULL);
	if (self->_northEastTree != NULL) {
		FlxQuadTree_destroy((FlxQuadTree *)self->_northEastTree);
	}
	AS3_STORE_FIELD(FlxQuadTree *, self, self->_northEastTree, NULL);
	if (self->_southEastTree != NULL) {
		FlxQuadTree_destroy((FlxQuadTree *)self->_southEastTree);
	}
	AS3_STORE_FIELD(FlxQuadTree *, self, self->_southEastTree, NULL);
	if (self->_southWestTree != NULL) {
		FlxQuadTree_destroy((FlxQuadTree *)self->_southWestTree);
	}
	AS3_STORE_FIELD(FlxQuadTree *, self, self->_southWestTree, NULL);
	FlxQuadTree__object = NULL;
	FlxQuadTree__processingCallback = any_obj(NULL);
	FlxQuadTree__notifyCallback = any_obj(NULL);
}

/**
 * Load objects and/or groups into the quad tree, and register notify and processing callbacks.
 *
 * @param ObjectOrGroup1	Any object that is or extends FlxObject or FlxGroup.
 * @param ObjectOrGroup2	Any object that is or extends FlxObject or FlxGroup.  If null, the first parameter will be checked against itself.
 * @param NotifyCallback	A function with the form <code>myFunction(Object1:FlxObject,Object2:FlxObject):void</code> that is called whenever two objects are found to overlap in world space, and either no ProcessCallback is specified, or the ProcessCallback returns true.
 * @param ProcessCallback	A function with the form <code>myFunction(Object1:FlxObject,Object2:FlxObject):Boolean</code> that is called whenever two objects are found to overlap in world space.  The NotifyCallback is only called if this function returns true.  See FlxObject.separate().
 */
void FlxQuadTree_load(FlxQuadTree *self, FlxBasic *ObjectOrGroup1, FlxBasic *ObjectOrGroup2, Any NotifyCallback, Any ProcessCallback)
{
	AS3_SELF(self);
	FlxQuadTree_add((FlxQuadTree *)self, ObjectOrGroup1, FlxQuadTree_A_LIST);
	if (ObjectOrGroup2 != NULL) {
		FlxQuadTree_add((FlxQuadTree *)self, ObjectOrGroup2, FlxQuadTree_B_LIST);
		FlxQuadTree__useBothLists = true;
	} else {
		FlxQuadTree__useBothLists = false;
	}
	FlxQuadTree__notifyCallback = NotifyCallback;
	FlxQuadTree__processingCallback = ProcessCallback;
}

/**
 * Call this function to add an object to the root of the tree.
 * This function will recursively add all group members, but
 * not the groups themselves.
 *
 * @param	ObjectOrGroup	FlxObjects are just added, FlxGroups are recursed and their applicable members added accordingly.
 * @param	List			A <code>uint</code> flag indicating the list to which you want to add the objects.  Options are <code>A_LIST</code> and <code>B_LIST</code>.
 */
void FlxQuadTree_add(FlxQuadTree *self, FlxBasic *ObjectOrGroup, uint32_t List)
{
	uint32_t i = 0;
	FlxBasic *basic = NULL;
	As3List *members = NULL;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	FlxQuadTree__list = List;
	if (as3_is((void *)ObjectOrGroup, &FlxGroup_class)) {
		i = 0;
		members = AS3_NN(FlxGroup *, (AS3_AS((void *)ObjectOrGroup, FlxGroup)))->members;
		l = AS3_UINT(AS3_NN(FlxGroup *, (AS3_AS((void *)ObjectOrGroup, FlxGroup)))->length);
		while (i < l) {
			basic = AS3_AS(any_to_inst((_t1 = members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
			if (((basic != NULL)) && AS3_NN(FlxBasic *, basic)->exists) {
				if (as3_is((void *)basic, &FlxGroup_class)) {
					FlxQuadTree_add((FlxQuadTree *)self, basic, List);
				} else if (as3_is((void *)basic, &FlxObject_class)) {
					FlxQuadTree__object = AS3_AS((void *)basic, FlxObject);
					if (AS3_NN(FlxObject *, FlxQuadTree__object)->exists && (AS3_NN(FlxObject *, FlxQuadTree__object)->allowCollisions != 0)) {
						FlxQuadTree__objectLeftEdge = AS3_NN(FlxObject *, FlxQuadTree__object)->x;
						FlxQuadTree__objectTopEdge = AS3_NN(FlxObject *, FlxQuadTree__object)->y;
						FlxQuadTree__objectRightEdge = (AS3_NN(FlxObject *, FlxQuadTree__object)->x + AS3_NN(FlxObject *, FlxQuadTree__object)->width);
						FlxQuadTree__objectBottomEdge = (AS3_NN(FlxObject *, FlxQuadTree__object)->y + AS3_NN(FlxObject *, FlxQuadTree__object)->height);
						FlxQuadTree_addObject((FlxQuadTree *)self);
					}
				}
			}
		}
	} else {
		FlxQuadTree__object = AS3_AS((void *)ObjectOrGroup, FlxObject);
		if (AS3_NN(FlxObject *, FlxQuadTree__object)->exists && (AS3_NN(FlxObject *, FlxQuadTree__object)->allowCollisions != 0)) {
			FlxQuadTree__objectLeftEdge = AS3_NN(FlxObject *, FlxQuadTree__object)->x;
			FlxQuadTree__objectTopEdge = AS3_NN(FlxObject *, FlxQuadTree__object)->y;
			FlxQuadTree__objectRightEdge = (AS3_NN(FlxObject *, FlxQuadTree__object)->x + AS3_NN(FlxObject *, FlxQuadTree__object)->width);
			FlxQuadTree__objectBottomEdge = (AS3_NN(FlxObject *, FlxQuadTree__object)->y + AS3_NN(FlxObject *, FlxQuadTree__object)->height);
			FlxQuadTree_addObject((FlxQuadTree *)self);
		}
	}
}

/**
 * Internal function for recursively navigating and creating the tree
 * while adding objects to the appropriate nodes.
 */
void FlxQuadTree_addObject(FlxQuadTree *self)
{
	AS3_SELF(self);
	/* If this quad (not its children) lies entirely inside this object, add it here */
	if (!self->_canSubdivide || ((((((self->_leftEdge >= FlxQuadTree__objectLeftEdge)) && ((self->_rightEdge <= FlxQuadTree__objectRightEdge))) && ((self->_topEdge >= FlxQuadTree__objectTopEdge))) && ((self->_bottomEdge <= FlxQuadTree__objectBottomEdge))))) {
		FlxQuadTree_addToList((FlxQuadTree *)self);
		return;
	}
	/* See if the selected object fits completely inside any of the quadrants */
	if (((FlxQuadTree__objectLeftEdge > self->_leftEdge)) && ((FlxQuadTree__objectRightEdge < self->_midpointX))) {
		if (((FlxQuadTree__objectTopEdge > self->_topEdge)) && ((FlxQuadTree__objectBottomEdge < self->_midpointY))) {
			if (self->_northWestTree == NULL) {
				AS3_STORE_FIELD(FlxQuadTree *, self, self->_northWestTree, FlxQuadTree_new(self->_leftEdge, self->_topEdge, self->_halfWidth, self->_halfHeight, self));
			}
			FlxQuadTree_addObject((FlxQuadTree *)self->_northWestTree);
			return;
		}
		if (((FlxQuadTree__objectTopEdge > self->_midpointY)) && ((FlxQuadTree__objectBottomEdge < self->_bottomEdge))) {
			if (self->_southWestTree == NULL) {
				AS3_STORE_FIELD(FlxQuadTree *, self, self->_southWestTree, FlxQuadTree_new(self->_leftEdge, self->_midpointY, self->_halfWidth, self->_halfHeight, self));
			}
			FlxQuadTree_addObject((FlxQuadTree *)self->_southWestTree);
			return;
		}
	}
	if (((FlxQuadTree__objectLeftEdge > self->_midpointX)) && ((FlxQuadTree__objectRightEdge < self->_rightEdge))) {
		if (((FlxQuadTree__objectTopEdge > self->_topEdge)) && ((FlxQuadTree__objectBottomEdge < self->_midpointY))) {
			if (self->_northEastTree == NULL) {
				AS3_STORE_FIELD(FlxQuadTree *, self, self->_northEastTree, FlxQuadTree_new(self->_midpointX, self->_topEdge, self->_halfWidth, self->_halfHeight, self));
			}
			FlxQuadTree_addObject((FlxQuadTree *)self->_northEastTree);
			return;
		}
		if (((FlxQuadTree__objectTopEdge > self->_midpointY)) && ((FlxQuadTree__objectBottomEdge < self->_bottomEdge))) {
			if (self->_southEastTree == NULL) {
				AS3_STORE_FIELD(FlxQuadTree *, self, self->_southEastTree, FlxQuadTree_new(self->_midpointX, self->_midpointY, self->_halfWidth, self->_halfHeight, self));
			}
			FlxQuadTree_addObject((FlxQuadTree *)self->_southEastTree);
			return;
		}
	}
	/* If it wasn't completely contained we have to check out the partial overlaps */
	if (((((FlxQuadTree__objectRightEdge > self->_leftEdge)) && ((FlxQuadTree__objectLeftEdge < self->_midpointX))) && ((FlxQuadTree__objectBottomEdge > self->_topEdge))) && ((FlxQuadTree__objectTopEdge < self->_midpointY))) {
		if (self->_northWestTree == NULL) {
			AS3_STORE_FIELD(FlxQuadTree *, self, self->_northWestTree, FlxQuadTree_new(self->_leftEdge, self->_topEdge, self->_halfWidth, self->_halfHeight, self));
		}
		FlxQuadTree_addObject((FlxQuadTree *)self->_northWestTree);
	}
	if (((((FlxQuadTree__objectRightEdge > self->_midpointX)) && ((FlxQuadTree__objectLeftEdge < self->_rightEdge))) && ((FlxQuadTree__objectBottomEdge > self->_topEdge))) && ((FlxQuadTree__objectTopEdge < self->_midpointY))) {
		if (self->_northEastTree == NULL) {
			AS3_STORE_FIELD(FlxQuadTree *, self, self->_northEastTree, FlxQuadTree_new(self->_midpointX, self->_topEdge, self->_halfWidth, self->_halfHeight, self));
		}
		FlxQuadTree_addObject((FlxQuadTree *)self->_northEastTree);
	}
	if (((((FlxQuadTree__objectRightEdge > self->_midpointX)) && ((FlxQuadTree__objectLeftEdge < self->_rightEdge))) && ((FlxQuadTree__objectBottomEdge > self->_midpointY))) && ((FlxQuadTree__objectTopEdge < self->_bottomEdge))) {
		if (self->_southEastTree == NULL) {
			AS3_STORE_FIELD(FlxQuadTree *, self, self->_southEastTree, FlxQuadTree_new(self->_midpointX, self->_midpointY, self->_halfWidth, self->_halfHeight, self));
		}
		FlxQuadTree_addObject((FlxQuadTree *)self->_southEastTree);
	}
	if (((((FlxQuadTree__objectRightEdge > self->_leftEdge)) && ((FlxQuadTree__objectLeftEdge < self->_midpointX))) && ((FlxQuadTree__objectBottomEdge > self->_midpointY))) && ((FlxQuadTree__objectTopEdge < self->_bottomEdge))) {
		if (self->_southWestTree == NULL) {
			AS3_STORE_FIELD(FlxQuadTree *, self, self->_southWestTree, FlxQuadTree_new(self->_leftEdge, self->_midpointY, self->_halfWidth, self->_halfHeight, self));
		}
		FlxQuadTree_addObject((FlxQuadTree *)self->_southWestTree);
	}
}

/**
 * Internal function for recursively adding objects to leaf lists.
 */
void FlxQuadTree_addToList(FlxQuadTree *self)
{
	FlxList *ot = NULL;
	AS3_SELF(self);
	if (FlxQuadTree__list == FlxQuadTree_A_LIST) {
		if (AS3_NN(FlxList *, self->_tailA)->object != NULL) {
			ot = self->_tailA;
			AS3_STORE_FIELD(FlxList *, self, self->_tailA, FlxList_new());
			AS3_STORE_FIELD(FlxList *, AS3_NN(FlxList *, ot), AS3_NN(FlxList *, ot)->next, self->_tailA);
		}
		AS3_STORE_WB(FlxObject *, AS3_NN(FlxList *, self->_tailA)->object, FlxQuadTree__object);
	} else {
		if (AS3_NN(FlxList *, self->_tailB)->object != NULL) {
			ot = self->_tailB;
			AS3_STORE_FIELD(FlxList *, self, self->_tailB, FlxList_new());
			AS3_STORE_FIELD(FlxList *, AS3_NN(FlxList *, ot), AS3_NN(FlxList *, ot)->next, self->_tailB);
		}
		AS3_STORE_WB(FlxObject *, AS3_NN(FlxList *, self->_tailB)->object, FlxQuadTree__object);
	}
	if (!self->_canSubdivide) {
		return;
	}
	if (self->_northWestTree != NULL) {
		FlxQuadTree_addToList((FlxQuadTree *)self->_northWestTree);
	}
	if (self->_northEastTree != NULL) {
		FlxQuadTree_addToList((FlxQuadTree *)self->_northEastTree);
	}
	if (self->_southEastTree != NULL) {
		FlxQuadTree_addToList((FlxQuadTree *)self->_southEastTree);
	}
	if (self->_southWestTree != NULL) {
		FlxQuadTree_addToList((FlxQuadTree *)self->_southWestTree);
	}
}

/**
 * <code>FlxQuadTree</code>'s other main function.  Call this after adding objects
 * using <code>FlxQuadTree.load()</code> to compare the objects that you loaded.
 *
 * @return	Whether or not any overlaps were found.
 */
bool FlxQuadTree_execute(FlxQuadTree *self)
{
	bool overlapProcessed = false;
	FlxList *iterator = NULL;
	AS3_SELF(self);
	overlapProcessed = false;
	if (AS3_NN(FlxList *, self->_headA)->object != NULL) {
		iterator = self->_headA;
		while (iterator != NULL) {
			FlxQuadTree__object = AS3_NN(FlxList *, iterator)->object;
			if (FlxQuadTree__useBothLists) {
				FlxQuadTree__iterator = self->_headB;
			} else {
				FlxQuadTree__iterator = AS3_NN(FlxList *, iterator)->next;
			}
			if (((((AS3_NN(FlxObject *, FlxQuadTree__object)->exists && (((int64_t)(AS3_NN(FlxObject *, FlxQuadTree__object)->allowCollisions) > (int64_t)0))) && ((FlxQuadTree__iterator != NULL))) && ((AS3_NN(FlxList *, FlxQuadTree__iterator)->object != NULL))) && AS3_NN(FlxObject *, AS3_NN(FlxList *, FlxQuadTree__iterator)->object)->exists) && FlxQuadTree_overlapNode((FlxQuadTree *)self)) {
				overlapProcessed = true;
			}
			iterator = AS3_NN(FlxList *, iterator)->next;
		}
	}
	/* Advance through the tree by calling overlap on each child */
	if (((self->_northWestTree != NULL)) && FlxQuadTree_execute((FlxQuadTree *)self->_northWestTree)) {
		overlapProcessed = true;
	}
	if (((self->_northEastTree != NULL)) && FlxQuadTree_execute((FlxQuadTree *)self->_northEastTree)) {
		overlapProcessed = true;
	}
	if (((self->_southEastTree != NULL)) && FlxQuadTree_execute((FlxQuadTree *)self->_southEastTree)) {
		overlapProcessed = true;
	}
	if (((self->_southWestTree != NULL)) && FlxQuadTree_execute((FlxQuadTree *)self->_southWestTree)) {
		overlapProcessed = true;
	}
	return overlapProcessed;
	return false;
}

/**
 * An internal function for comparing an object against the contents of a node.
 *
 * @return	Whether or not any overlaps were found.
 */
bool FlxQuadTree_overlapNode(FlxQuadTree *self)
{
	bool overlapProcessed = false;
	FlxObject *checkObject = NULL;
	AS3_SELF(self);
	/* Walk the list and check for overlaps */
	overlapProcessed = false;
	while (FlxQuadTree__iterator != NULL) {
		if (!(AS3_NN(FlxObject *, FlxQuadTree__object)->exists) || (((int64_t)(AS3_NN(FlxObject *, FlxQuadTree__object)->allowCollisions) <= (int64_t)0))) {
			break;
		}
		checkObject = AS3_NN(FlxList *, FlxQuadTree__iterator)->object;
		if ((((FlxQuadTree__object == checkObject)) || !(AS3_NN(FlxObject *, checkObject)->exists)) || (((int64_t)(AS3_NN(FlxObject *, checkObject)->allowCollisions) <= (int64_t)0))) {
			FlxQuadTree__iterator = AS3_NN(FlxList *, FlxQuadTree__iterator)->next;
			continue;
		}
		/* calculate bulk hull for _object */
		FlxQuadTree__objectHullX = (((AS3_NN(FlxObject *, FlxQuadTree__object)->x < AS3_NN(FlxPoint *, AS3_NN(FlxObject *, FlxQuadTree__object)->last)->x)) ? AS3_NN(FlxObject *, FlxQuadTree__object)->x : AS3_NN(FlxPoint *, AS3_NN(FlxObject *, FlxQuadTree__object)->last)->x);
		FlxQuadTree__objectHullY = (((AS3_NN(FlxObject *, FlxQuadTree__object)->y < AS3_NN(FlxPoint *, AS3_NN(FlxObject *, FlxQuadTree__object)->last)->y)) ? AS3_NN(FlxObject *, FlxQuadTree__object)->y : AS3_NN(FlxPoint *, AS3_NN(FlxObject *, FlxQuadTree__object)->last)->y);
		FlxQuadTree__objectHullWidth = (AS3_NN(FlxObject *, FlxQuadTree__object)->x - AS3_NN(FlxPoint *, AS3_NN(FlxObject *, FlxQuadTree__object)->last)->x);
		FlxQuadTree__objectHullWidth = (AS3_NN(FlxObject *, FlxQuadTree__object)->width + ((((FlxQuadTree__objectHullWidth > 0)) ? FlxQuadTree__objectHullWidth : (-FlxQuadTree__objectHullWidth))));
		FlxQuadTree__objectHullHeight = (AS3_NN(FlxObject *, FlxQuadTree__object)->y - AS3_NN(FlxPoint *, AS3_NN(FlxObject *, FlxQuadTree__object)->last)->y);
		FlxQuadTree__objectHullHeight = (AS3_NN(FlxObject *, FlxQuadTree__object)->height + ((((FlxQuadTree__objectHullHeight > 0)) ? FlxQuadTree__objectHullHeight : (-FlxQuadTree__objectHullHeight))));
		/* calculate bulk hull for checkObject */
		FlxQuadTree__checkObjectHullX = (((AS3_NN(FlxObject *, checkObject)->x < AS3_NN(FlxPoint *, AS3_NN(FlxObject *, checkObject)->last)->x)) ? AS3_NN(FlxObject *, checkObject)->x : AS3_NN(FlxPoint *, AS3_NN(FlxObject *, checkObject)->last)->x);
		FlxQuadTree__checkObjectHullY = (((AS3_NN(FlxObject *, checkObject)->y < AS3_NN(FlxPoint *, AS3_NN(FlxObject *, checkObject)->last)->y)) ? AS3_NN(FlxObject *, checkObject)->y : AS3_NN(FlxPoint *, AS3_NN(FlxObject *, checkObject)->last)->y);
		FlxQuadTree__checkObjectHullWidth = (AS3_NN(FlxObject *, checkObject)->x - AS3_NN(FlxPoint *, AS3_NN(FlxObject *, checkObject)->last)->x);
		FlxQuadTree__checkObjectHullWidth = (AS3_NN(FlxObject *, checkObject)->width + ((((FlxQuadTree__checkObjectHullWidth > 0)) ? FlxQuadTree__checkObjectHullWidth : (-FlxQuadTree__checkObjectHullWidth))));
		FlxQuadTree__checkObjectHullHeight = (AS3_NN(FlxObject *, checkObject)->y - AS3_NN(FlxPoint *, AS3_NN(FlxObject *, checkObject)->last)->y);
		FlxQuadTree__checkObjectHullHeight = (AS3_NN(FlxObject *, checkObject)->height + ((((FlxQuadTree__checkObjectHullHeight > 0)) ? FlxQuadTree__checkObjectHullHeight : (-FlxQuadTree__checkObjectHullHeight))));
		/* check for intersection of the two hulls */
		if ((((((FlxQuadTree__objectHullX + FlxQuadTree__objectHullWidth) > FlxQuadTree__checkObjectHullX)) && ((FlxQuadTree__objectHullX < (FlxQuadTree__checkObjectHullX + FlxQuadTree__checkObjectHullWidth)))) && (((FlxQuadTree__objectHullY + FlxQuadTree__objectHullHeight) > FlxQuadTree__checkObjectHullY))) && ((FlxQuadTree__objectHullY < (FlxQuadTree__checkObjectHullY + FlxQuadTree__checkObjectHullHeight)))) {
			/* Execute callback functions if they exist */
			if ((any_is_null(FlxQuadTree__processingCallback)) || any_to_bool(any_callv(FlxQuadTree__processingCallback, 2, (Any[]){any_obj(FlxQuadTree__object), any_obj(checkObject)}))) {
				overlapProcessed = true;
			}
			if (overlapProcessed && (!any_is_null(FlxQuadTree__notifyCallback))) {
				any_callv(FlxQuadTree__notifyCallback, 2, (Any[]){any_obj(FlxQuadTree__object), any_obj(checkObject)});
			}
		}
		FlxQuadTree__iterator = AS3_NN(FlxList *, FlxQuadTree__iterator)->next;
	}
	return overlapProcessed;
	return false;
}

void FlxQuadTree_static_init(void)
{
}
