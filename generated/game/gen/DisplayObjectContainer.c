/* flash/display/DisplayObjectContainer.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT DisplayObjectContainer_gvt = {
	.DisplayObject_contentRect = (void *)DisplayObject_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)DisplayObject_renderContent,
	.DisplayObject_sigOf = (void *)DisplayObjectContainer_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)DisplayObject_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)DisplayObject_contentCacheKey,
	.DisplayObject_pixelContent = (void *)DisplayObject_pixelContent,
	.DisplayObject_contentRecordable = (void *)DisplayObject_contentRecordable,
	.DisplayObject_drawContent = (void *)DisplayObject_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef DisplayObjectContainer_gcRefs[] = {
	{(uint16_t)offsetof(DisplayObjectContainer, _listeners), 1},
	{(uint16_t)offsetof(DisplayObjectContainer, _dispatchTarget), 1},
	{(uint16_t)offsetof(DisplayObjectContainer, name), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, _mask), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, _maskOwner), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, _parent), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, loadedBy), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, blendMode), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, filters), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, scrollRect), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, opaqueBackground), 1},
	{(uint16_t)offsetof(DisplayObjectContainer, accessibilityProperties), 1},
	{(uint16_t)offsetof(DisplayObjectContainer, scale9Grid), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, _clipBd), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, _filterBd), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, _cacheBd), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, _ct), 0},
	{(uint16_t)offsetof(DisplayObjectContainer, focusRect), 1},
	{(uint16_t)offsetof(DisplayObjectContainer, contextMenu), 1},
	{(uint16_t)offsetof(DisplayObjectContainer, _children), 0},
};
const As3Class DisplayObjectContainer_class = {
	"DisplayObjectContainer", &InteractiveObject_class, (void *(*)(void))DisplayObjectContainer_new,
	.gvt = &DisplayObjectContainer_gvt,
	.gcRefs = DisplayObjectContainer_gcRefs,
	.gcRefCount = 20,
};

DisplayObjectContainer *DisplayObjectContainer_new(void)
{
	if (!DisplayObjectContainer_inited)
		DisplayObjectContainer_static_init();
	DisplayObjectContainer *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &DisplayObjectContainer_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	DisplayObjectContainer_ctor(self);
	return self;
}

void DisplayObjectContainer_ctor(DisplayObjectContainer *self)
{
	SUPER(InteractiveObject_ctor((InteractiveObject *)self));
}

int32_t DisplayObjectContainer_get_numChildren(DisplayObjectContainer *self)
{
	AS3_SELF(self);
	return (int32_t)(List_length(AS3_NN(As3List *, self->_children)));
	return 0;
}

/* with shapeFlag the shapes of the content, not the box around all of it (a hole between two children is */
/* no hit): each child's own test, then the container's own drawing */
bool DisplayObjectContainer_hitTestLocal(DisplayObjectContainer *self, Number lx, Number ly)
{
	int32_t i = 0;
	AS3_SELF(self);
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, self->_children))); i++) {
		if (DisplayObject_hitTestFromParent((DisplayObject *)(AS3_AS(any_to_inst(List_get(self->_children, i)), DisplayObject)), lx, ly)) {
			return true;
		}
	}
	return V_DisplayObject_contentHitTest(self, lx, ly);
	return false;
}

bool DisplayObjectContainer_hitTestPoint(DisplayObjectContainer *self, Number x, Number y, bool shapeFlag)
{
	AS3_SELF(self);
	if (!shapeFlag || ((int64_t)(List_length(AS3_NN(As3List *, self->_children))) == (int64_t)0)) {
		return SUPER(DisplayObject_hitTestPoint((DisplayObject *)self, x, y, shapeFlag));
	}
	if (!(DisplayObject_stageToLocalXY((DisplayObject *)self, x, y))) {
		return false;
	}
	return V_DisplayObject_hitTestLocal(self, DisplayObject_hitLocalX, DisplayObject_hitLocalY);
	return false;
}

InteractiveObject *DisplayObjectContainer_mouseTargetAt(DisplayObjectContainer *self, Number x, Number y)
{
	bool passed = false;
	int32_t i = 0;
	DisplayObject *c = NULL;
	Number qx = NAN;
	Number qy = NAN;
	Point *at = NULL;
	Point *moved = NULL;
	InteractiveObject *hit = NULL;
	DisplayObjectContainer *box = NULL;
	InteractiveObject *inner = NULL;
	As3List *own = NULL;
	As3List *b = NULL;
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	AS3_SELF(self);
	passed = false;
	self->passedUp = false;
	for (i = (int32_t)(uint32_t)(((int64_t)(List_length(AS3_NN(As3List *, self->_children))) - 1)); i >= 0; i--) {
		c = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, i), List_getObj(self->_children, i), &DisplayObject_class);
		if (!(AS3_NN(DisplayObject *, c)->visible)) {
			continue;
		}
		/* as it is drawn (renderClipped): a mask object is not drawn, an object shows only inside */
		/* its scrollRect and where its mask is (the mask's bounds); the stylus went to what was */
		/* cut away and to the masks themselves (audit EKT-07, 2026-11-25) */
		if (DisplayObject_isMaskObject((DisplayObject *)c)) {
			continue;
		}
		/* the point the object's own drawing and its children are tested at: with a scrollRect they are */
		/* drawn moved by -scrollRect.x, -scrollRect.y (renderClipped), the matrices do not have that, */
		/* so the point moves the other way. They were tested where they would be unscrolled: the */
		/* stylus hit the wrong child (code scan KS-65) */
		qx = x;
		qy = y;
		if (AS3_NN(DisplayObject *, c)->scrollRect != NULL) {
			at = DisplayObject_globalToLocal((DisplayObject *)c, Point_alloc(x, y));
			if ((((at->x < 0) || (at->y < 0)) || (at->x >= (AS3_NN(DisplayObject *, c)->scrollRect)->width)) || (at->y >= (AS3_NN(DisplayObject *, c)->scrollRect)->height)) {
				continue;
			}
			moved = DisplayObject_localToGlobal((DisplayObject *)c, Point_alloc((at->x + (AS3_NN(DisplayObject *, c)->scrollRect)->x), (at->y + (AS3_NN(DisplayObject *, c)->scrollRect)->y)));
			qx = moved->x;
			qy = moved->y;
		}
		if ((DisplayObject_get_mask(c) != NULL) && !(V_DisplayObject_hitTestPoint(DisplayObject_get_mask(c), x, y, false))) {
			continue;
		}
		hit = NULL;
		if (as3_is((void *)c, &DisplayObjectContainer_class)) {
			box = ((DisplayObjectContainer *)as3_cast((void *)c, &DisplayObjectContainer_class));
			inner = DisplayObjectContainer_mouseTargetAt((DisplayObjectContainer *)box, qx, qy);
			if (inner != NULL) {
				hit = (AS3_NN(DisplayObjectContainer *, box)->mouseChildren ? inner : (InteractiveObject *)box);
			} else if (AS3_NN(DisplayObjectContainer *, box)->passedUp) {
				passed = true;
			}
		} else if (DisplayObject_mouseHitTest((DisplayObject *)c, qx, qy)) {
			hit = (as3_is((void *)c, &InteractiveObject_class) ? ((InteractiveObject *)as3_cast((void *)c, &InteractiveObject_class)) : (InteractiveObject *)self);
		}
		if (hit != NULL) {
			if (AS3_NN(InteractiveObject *, hit)->mouseEnabled) {
				return hit;
			}
			passed = true;
		}
	}
	/* the container's own drawing (a Sprite's graphics) */
	own = V_DisplayObject_contentRect(self);
	if (own != NULL) {
		b = (_t1 = any_to_num(List_get(own, 0)), _t2 = any_to_num(List_get(own, 1)), _t3 = (any_to_num(List_get(own, 2)) - any_to_num(List_get(own, 0))), _t4 = (any_to_num(List_get(own, 3)) - any_to_num(List_get(own, 1))), ((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), DisplayObject_rectThrough(_t1, _t2, _t3, _t4, DisplayObject_concatenatedMatrix((DisplayObject *)self))));
		if (((((b != NULL) && (x >= any_to_num(List_get(b, 0)))) && (x < any_to_num(List_get(b, 2)))) && (y >= any_to_num(List_get(b, 1)))) && (y < any_to_num(List_get(b, 3)))) {
			passed = true;
		}
	}
	if (passed && self->mouseEnabled) {
		return (InteractiveObject *)self;
	}
	self->passedUp = passed;
	return NULL;
	return NULL;
}

/* flash.display.DisplayObjectContainer.getObjectsUnderPoint: every object whose hit box covers */
/* the stage point (visible and mask are not checked), in drawing order; a child comes before */
/* the objects inside it */
As3List *DisplayObjectContainer_getObjectsUnderPoint(DisplayObjectContainer *self, Point *point)
{
	As3List *out = NULL;
	int32_t i = 0;
	DisplayObject *c = NULL;
	AS3_SELF(self);
	out = List_new();
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, self->_children))); i++) {
		c = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, i), List_getObj(self->_children, i), &DisplayObject_class);
		if (V_DisplayObject_hitTestPoint(c, point->x, point->y, false)) {
			List_push(AS3_NN(As3List *, out), any_obj(c));
		}
		if (as3_is((void *)c, &DisplayObjectContainer_class)) {
			out = List_concat(AS3_NN(As3List *, out), any_obj(DisplayObjectContainer_getObjectsUnderPoint((DisplayObjectContainer *)((DisplayObjectContainer *)as3_cast((void *)c, &DisplayObjectContainer_class)), point)));
		}
	}
	return out;
	return NULL;
}

/* the document class joins the stage while it is made (DisplayObject.adoptingStage): no events then, */
/* its own children made in its constructor already got theirs (they were added to the stage) */
void DisplayObjectContainer_adoptDocument(DisplayObjectContainer *self, DisplayObject *child)
{
	AS3_SELF(self);
	List_push(AS3_NN(As3List *, self->_children), any_obj(child));
	AS3_STORE_FIELD(DisplayObjectContainer *, AS3_NN(DisplayObject *, child), AS3_NN(DisplayObject *, child)->_parent, self);
}

/* After the document class's constructor (the platform calls it): the document class itself gets ADDED and */
/* ADDED_TO_STAGE once, as a Flash program expects (Big Pixel Racing's preloader and its Main wait for */
/* ADDED_TO_STAGE in their constructors, with no `if (stage)` before it). */
void DisplayObjectContainer_documentReady(DisplayObjectContainer *self, DisplayObject *doc)
{
	AS3_SELF(self);
	if ((doc == NULL) || (AS3_NN(DisplayObject *, doc)->_parent != self)) {
		return;
	}
	if (EventDispatcher_hasEventListener((EventDispatcher *)doc, Event_ADDED)) {
		EventDispatcher_dispatchEvent((EventDispatcher *)doc, Event_new(Event_ADDED, true, false));
	}
	if (((AS3_NN(DisplayObject *, doc)->_parent == self) && (DisplayObject_get_stage((DisplayObject *)self) != NULL)) && EventDispatcher_hasEventListener((EventDispatcher *)doc, Event_ADDED_TO_STAGE)) {
		EventDispatcher_dispatchEvent((EventDispatcher *)doc, Event_new(Event_ADDED_TO_STAGE, false, false));
	}
}

DisplayObject *DisplayObjectContainer_addChild(DisplayObjectContainer *self, DisplayObject *child)
{
	int32_t at = 0;
	AS3_SELF(self);
	at = (int32_t)(List_length(AS3_NN(As3List *, self->_children)));
	if ((child != NULL) && (AS3_NN(DisplayObject *, child)->_parent == self)) {
		at--;
	}
	return DisplayObjectContainer_addChildAt((DisplayObjectContainer *)self, child, at);
	return NULL;
}

DisplayObject *DisplayObjectContainer_addChildAt(DisplayObjectContainer *self, DisplayObject *child, int32_t index_)
{
	DisplayObjectContainer *p = NULL;
	AS3_SELF(self);
	if (child == NULL) {
		as3_throw(any_obj(TypeError_new("Error #2007: Parameter child must be non-null.", 2007)));
	}
	if ((void *)child == (void *)self) {
		as3_throw(any_obj(ArgumentError_new("Error #2024: An object cannot be added as a child of itself.", 2024)));
	}
	for (p = self->_parent; p != NULL; p = AS3_NN(DisplayObjectContainer *, p)->_parent) {
		if ((void *)p == (void *)child) {
			as3_throw(any_obj(ArgumentError_new("Error #2150: An object cannot be added as a child to one of it's children (or children's children, etc.).", 2150)));
		}
	}
	if (AS3_NN(DisplayObject *, child)->_parent == self) {
		if ((index_ < 0) || ((int64_t)index_ >= (int64_t)(List_length(AS3_NN(As3List *, self->_children))))) {
			as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
		}
		List_spliceDrop(AS3_NN(As3List *, self->_children), List_indexOf(AS3_NN(As3List *, self->_children), any_obj(child)), 1, NULL);
		List_spliceDrop(AS3_NN(As3List *, self->_children), index_, 0, LIST(any_obj(child)));
		return child;
	}
	if ((index_ < 0) || ((int64_t)index_ > (int64_t)(List_length(AS3_NN(As3List *, self->_children))))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	if (AS3_NN(DisplayObject *, child)->_parent != NULL) {
		DisplayObjectContainer_removeChild((DisplayObjectContainer *)(AS3_NN(DisplayObject *, child)->_parent), child);
	}
	List_spliceDrop(AS3_NN(As3List *, self->_children), index_, 0, LIST(any_obj(child)));
	AS3_STORE_FIELD(DisplayObjectContainer *, AS3_NN(DisplayObject *, child), AS3_NN(DisplayObject *, child)->_parent, self);
	if ((EventDispatcher_inited ? (void)0 : EventDispatcher_static_init()), EventDispatcher_hasAnyListener(Event_ADDED)) {
		EventDispatcher_dispatchEvent((EventDispatcher *)child, Event_new(Event_ADDED, true, false));
	}
	/* an ADDED listener may have moved the child: off the stage it gets no ADDED_TO_STAGE, and */
	/* moved to another container that one's addChild sent it already (audit EKT-08, 2026-11-25) */
	if (((AS3_NN(DisplayObject *, child)->_parent == self) && ((EventDispatcher_inited ? (void)0 : EventDispatcher_static_init()), EventDispatcher_hasAnyListener(Event_ADDED_TO_STAGE))) && (DisplayObject_get_stage((DisplayObject *)self) != NULL)) {
		DisplayObjectContainer_broadcastTree(child, Event_ADDED_TO_STAGE);
	}
	return child;
	return NULL;
}

/* the event to o, then to each descendant of o (depth first, in child order) */
void DisplayObjectContainer_broadcastTree(DisplayObject *o, const char *type)
{
	DisplayObjectContainer *c = NULL;
	As3List *now = NULL;
	int32_t i = 0;
	if (EventDispatcher_hasEventListener((EventDispatcher *)o, type)) {
		EventDispatcher_dispatchEvent((EventDispatcher *)o, Event_new(type, false, false));
	}
	c = AS3_AS((void *)o, DisplayObjectContainer);
	if ((c == NULL) || ((int64_t)(List_length(AS3_NN(As3List *, AS3_NN(DisplayObjectContainer *, c)->_children))) == (int64_t)0)) {
		return;
	}
	now = List_slice(AS3_NN(As3List *, AS3_NN(DisplayObjectContainer *, c)->_children), 0, 16777215);
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, now))); i++) {
		DisplayObjectContainer_broadcastTree(AS3_ITEM_TO(DisplayObject *, List_get(now, i), List_getObj(now, i), &DisplayObject_class), type);
	}
}

DisplayObject *DisplayObjectContainer_removeChild(DisplayObjectContainer *self, DisplayObject *child)
{
	int32_t i = 0;
	AS3_SELF(self);
	i = ((child == NULL) ? (-1) : List_indexOf(AS3_NN(As3List *, self->_children), any_obj(child)));
	if (i < 0) {
		as3_throw(any_obj(ArgumentError_new("Error #2025: The supplied DisplayObject must be a child of the caller.", 2025)));
	}
	return DisplayObjectContainer_removeChildAt((DisplayObjectContainer *)self, i);
	return NULL;
}

DisplayObject *DisplayObjectContainer_removeChildAt(DisplayObjectContainer *self, int32_t index_)
{
	DisplayObject *child = NULL;
	AS3_SELF(self);
	if ((index_ < 0) || ((int64_t)index_ >= (int64_t)(List_length(AS3_NN(As3List *, self->_children))))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	child = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, index_), List_getObj(self->_children, index_), &DisplayObject_class);
	if ((EventDispatcher_inited ? (void)0 : EventDispatcher_static_init()), EventDispatcher_hasAnyListener(Event_REMOVED)) {
		EventDispatcher_dispatchEvent((EventDispatcher *)child, Event_new(Event_REMOVED, true, false));
	}
	if (((EventDispatcher_inited ? (void)0 : EventDispatcher_static_init()), EventDispatcher_hasAnyListener(Event_REMOVED_FROM_STAGE)) && (DisplayObject_get_stage((DisplayObject *)self) != NULL)) {
		DisplayObjectContainer_broadcastTree(child, Event_REMOVED_FROM_STAGE);
	}
	index_ = List_indexOf(AS3_NN(As3List *, self->_children), any_obj(child));
	/* a listener may have moved it */
	if (index_ >= 0) {
		List_spliceDrop(AS3_NN(As3List *, self->_children), index_, 1, NULL);
		AS3_STORE_FIELD(DisplayObjectContainer *, AS3_NN(DisplayObject *, child), AS3_NN(DisplayObject *, child)->_parent, NULL);
	}
	return child;
	return NULL;
}

void DisplayObjectContainer_removeChildren(DisplayObjectContainer *self, int32_t beginIndex, int32_t endIndex)
{
	As3List *gone = NULL;
	int32_t i = 0;
	DisplayObject *child = NULL;
	AS3_SELF(self);
	/* with the default endIndex a beginIndex that names no child (past the last, or negative) removes nothing: */
	/* Ruffle does not throw there (audit RF-09) */
	if (endIndex == 2147483647) {
		if ((beginIndex < 0) || ((int64_t)beginIndex >= (int64_t)(List_length(AS3_NN(As3List *, self->_children))))) {
			return;
		}
		endIndex = (int32_t)(uint32_t)(((int64_t)(List_length(AS3_NN(As3List *, self->_children))) - 1));
	}
	if (((int64_t)(List_length(AS3_NN(As3List *, self->_children))) == (int64_t)0) && (beginIndex == 0)) {
		return;
	}
	if (((beginIndex < 0) || (endIndex < beginIndex)) || ((int64_t)endIndex >= (int64_t)(List_length(AS3_NN(As3List *, self->_children))))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	/* the children to remove are taken first: a REMOVED listener that adds, moves or removes children */
	/* does not change which ones go */
	gone = List_slice(AS3_NN(As3List *, self->_children), beginIndex, (int32_t)(uint32_t)(((int64_t)endIndex + 1)));
	for (i = (int32_t)(uint32_t)(((int64_t)(List_length(AS3_NN(As3List *, gone))) - 1)); i >= 0; i--) {
		child = AS3_ITEM_TO(DisplayObject *, List_get(gone, i), List_getObj(gone, i), &DisplayObject_class);
		if (AS3_NN(DisplayObject *, child)->_parent == self) {
			DisplayObjectContainer_removeChild((DisplayObjectContainer *)self, child);
		}
	}
}

DisplayObject *DisplayObjectContainer_getChildAt(DisplayObjectContainer *self, int32_t index_)
{
	AS3_SELF(self);
	if ((index_ < 0) || ((int64_t)index_ >= (int64_t)(List_length(AS3_NN(As3List *, self->_children))))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	return AS3_ITEM_TO(DisplayObject *, List_get(self->_children, index_), List_getObj(self->_children, index_), &DisplayObject_class);
	return NULL;
}

DisplayObject *DisplayObjectContainer_getChildByName(DisplayObjectContainer *self, const char *name)
{
	int32_t i = 0;
	AS3_SELF(self);
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, self->_children))); i++) {
		if (as3_streq(AS3_NN(DisplayObject *, (AS3_AS(any_to_inst(List_get(self->_children, i)), DisplayObject)))->name, name)) {
			return AS3_ITEM_TO(DisplayObject *, List_get(self->_children, i), List_getObj(self->_children, i), &DisplayObject_class);
		}
	}
	return NULL;
	return NULL;
}

int32_t DisplayObjectContainer_getChildIndex(DisplayObjectContainer *self, DisplayObject *child)
{
	int32_t i = 0;
	AS3_SELF(self);
	i = List_indexOf(AS3_NN(As3List *, self->_children), any_obj(child));
	if (i < 0) {
		as3_throw(any_obj(ArgumentError_new("Error #2025: The supplied DisplayObject must be a child of the caller.", 2025)));
	}
	return i;
	return 0;
}

void DisplayObjectContainer_setChildIndex(DisplayObjectContainer *self, DisplayObject *child, int32_t index_)
{
	int32_t i = 0;
	AS3_SELF(self);
	i = DisplayObjectContainer_getChildIndex((DisplayObjectContainer *)self, child);
	if ((index_ < 0) || ((int64_t)index_ >= (int64_t)(List_length(AS3_NN(As3List *, self->_children))))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	List_spliceDrop(AS3_NN(As3List *, self->_children), i, 1, NULL);
	List_spliceDrop(AS3_NN(As3List *, self->_children), index_, 0, LIST(any_obj(child)));
}

void DisplayObjectContainer_swapChildrenAt(DisplayObjectContainer *self, int32_t index1, int32_t index2)
{
	DisplayObject *t = NULL;
	AS3_SELF(self);
	if ((((index1 < 0) || ((int64_t)index1 >= (int64_t)(List_length(AS3_NN(As3List *, self->_children))))) || (index2 < 0)) || ((int64_t)index2 >= (int64_t)(List_length(AS3_NN(As3List *, self->_children))))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	t = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, index1), List_getObj(self->_children, index1), &DisplayObject_class);
	List_set(self->_children, index1, List_get(self->_children, index2));
	List_set(self->_children, index2, any_obj(t));
}

void DisplayObjectContainer_swapChildren(DisplayObjectContainer *self, DisplayObject *child1, DisplayObject *child2)
{
	int32_t _t1;
	AS3_SELF(self);
	_t1 = DisplayObjectContainer_getChildIndex((DisplayObjectContainer *)self, child1), DisplayObjectContainer_swapChildrenAt((DisplayObjectContainer *)self, _t1, DisplayObjectContainer_getChildIndex((DisplayObjectContainer *)self, child2));
}

bool DisplayObjectContainer_contains(DisplayObjectContainer *self, DisplayObject *child)
{
	DisplayObject *o = NULL;
	AS3_SELF(self);
	for (o = child; o != NULL; o = (DisplayObject *)AS3_NN(DisplayObject *, o)->_parent) {
		if ((void *)o == (void *)self) {
			return true;
		}
	}
	return false;
	return false;
}

/* DisplayObject.sigOf: the container's own look, then the children in order */
Number DisplayObjectContainer_sigOf(DisplayObjectContainer *self, Number h)
{
	AS3_SELF(self);
	h = DisplayObject_sigBase((DisplayObject *)self, h);
	return (DisplayObject_sigBad ? h : DisplayObjectContainer_sigChildren((DisplayObjectContainer *)self, h));
	return NAN;
}

Number DisplayObjectContainer_sigChildren(DisplayObjectContainer *self, Number h)
{
	AS3_SELF(self);
	return DisplayObjectContainer_sigRange((DisplayObjectContainer *)self, ((h * 0.97) + (List_length(AS3_NN(As3List *, self->_children)) * 1.9)), 0, (int32_t)(List_length(AS3_NN(As3List *, self->_children))));
	return NAN;
}

/* the children from up to (not including) to */
Number DisplayObjectContainer_sigRange(DisplayObjectContainer *self, Number h, int32_t from, int32_t to)
{
	int32_t i = 0;
	DisplayObject *c = NULL;
	AS3_SELF(self);
	for (i = from; i < to; i++) {
		c = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, i), List_getObj(self->_children, i), &DisplayObject_class);
		if ((!(AS3_NN(DisplayObject *, c)->visible) || (AS3_NN(DisplayObject *, c)->alpha <= 0)) || DisplayObject_isMaskObject((DisplayObject *)c)) {
			h = ((h * 0.97) + 7.7);
			/* not drawn (renderTree skips these): only that it is not */
			continue;
		}
		h = V_DisplayObject_sigOf(c, h);
		if (DisplayObject_sigBad) {
			return h;
		}
	}
	return h;
	return NAN;
}

/* the rectangle (xmin, ymin, xmax, ymax) the children from up to to cover, in this object's space; null: none */
As3List *DisplayObjectContainer_rangeBounds(DisplayObjectContainer *self, int32_t from, int32_t to)
{
	As3List *r = NULL;
	int32_t i = 0;
	DisplayObject *c = NULL;
	Rectangle *b = NULL;
	As3List *_t1;
	Number _t2;
	As3List *_t3;
	Number _t4;
	As3List *_t5;
	Number _t6;
	As3List *_t7;
	Number _t8;
	AS3_SELF(self);
	r = NULL;
	for (i = from; i < to; i++) {
		c = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, i), List_getObj(self->_children, i), &DisplayObject_class);
		if ((!(AS3_NN(DisplayObject *, c)->visible) || (AS3_NN(DisplayObject *, c)->alpha <= 0)) || DisplayObject_isMaskObject((DisplayObject *)c)) {
			continue;
		}
		b = DisplayObject_getBounds((DisplayObject *)c, (DisplayObject *)self);
		if ((b->width <= 0) && (b->height <= 0)) {
			continue;
		}
		if (r == NULL) {
			r = LIST(any_num(b->x), any_num(b->y), any_num(Rectangle_get_right(b)), any_num(Rectangle_get_bottom(b)));
		} else {
			_t1 = r, _t2 = Math_min(any_to_num(List_get(r, 0)), b->x), List_set(_t1, 0, any_num(_t2));
			_t3 = r, _t4 = Math_min(any_to_num(List_get(r, 1)), b->y), List_set(_t3, 1, any_num(_t4));
			_t5 = r, _t6 = Math_max(any_to_num(List_get(r, 2)), Rectangle_get_right(b)), List_set(_t5, 2, any_num(_t6));
			_t7 = r, _t8 = Math_max(any_to_num(List_get(r, 3)), Rectangle_get_bottom(b)), List_set(_t7, 3, any_num(_t8));
		}
	}
	return r;
	return NULL;
}

void DisplayObjectContainer_renderTree(DisplayObjectContainer *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	const char *above = NULL;
	AS3_SELF(self);
	above = DisplayObject_blendFromAbove;
	if (!as3_streq(self->blendMode, "normal") && !as3_streq(self->blendMode, "layer")) {
		DisplayObject_blendFromAbove = self->blendMode;
	}
	V_DisplayObject_drawContent(self, target, m, ct);
	DisplayObjectContainer_renderRange((DisplayObjectContainer *)self, target, m, ct, 0, (int32_t)(List_length(AS3_NN(As3List *, self->_children))));
	DisplayObject_blendFromAbove = above;
}

/* the children from up to to, as renderTree draws them (the caller has set blendFromAbove) */
void DisplayObjectContainer_renderRange(DisplayObjectContainer *self, BitmapData *target, Matrix *m, ColorTransform *ct, int32_t from, int32_t to)
{
	int32_t depth = 0;
	Matrix *cm = NULL;
	ColorTransform *cct = NULL;
	int32_t i = 0;
	DisplayObject *c = NULL;
	Matrix *nm = NULL;
	ColorTransform *nct = NULL;
	AS3_SELF(self);
	if ((from >= to) || ((int64_t)from >= (int64_t)(List_length(AS3_NN(As3List *, self->_children))))) {
		return;
	}
	depth = DisplayObject__rDepth;
	cm = ((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), DisplayObject_renderScratchM(depth));
	cct = ((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), DisplayObject_renderScratchCT(depth));
	DisplayObject__rDepth = (int32_t)(uint32_t)(((int64_t)depth + 1));
	for (i = from; (i < to) && ((int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, self->_children)))); i++) {
		c = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, i), List_getObj(self->_children, i), &DisplayObject_class);
		if ((!(AS3_NN(DisplayObject *, c)->visible) || (AS3_NN(DisplayObject *, c)->alpha <= 0)) || DisplayObject_isMaskObject((DisplayObject *)c)) {
			continue;
		}
		/* an object that is another's mask is not drawn itself (Flash) */
		nm = DisplayObject_matrixInTo((DisplayObject *)c, m, cm);
		nct = DisplayObject_childCTTo((DisplayObject *)c, ct, cct);
		if ((AS3_NN(DisplayObject *, c)->scrollRect != NULL) || (DisplayObject_get_mask(c) != NULL)) {
			DisplayObject_renderClipped((DisplayObject *)c, target, nm, nct);
		} else if ((AS3_NN(DisplayObject *, c)->filters != NULL) && ((int64_t)(List_length(AS3_NN(As3List *, AS3_NN(DisplayObject *, c)->filters))) > (int64_t)0)) {
			DisplayObject_renderFiltered((DisplayObject *)c, target, nm, nct);
		} else {
			V_DisplayObject_renderTree(c, target, nm, nct);
		}
	}
	DisplayObject__rDepth = depth;
}

/* the content and every child (DisplayObject: bounds without Arrays) */
void DisplayObjectContainer_addBounds(DisplayObjectContainer *self, Number a, Number b, Number c, Number d, Number tx, Number ty)
{
	int32_t i = 0;
	DisplayObject *o = NULL;
	AS3_SELF(self);
	SUPER(DisplayObject_addBounds((DisplayObject *)self, a, b, c, d, tx, ty));
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, self->_children))); i++) {
		o = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, i), List_getObj(self->_children, i), &DisplayObject_class);
		DisplayObject_addBoundsAsChild((DisplayObject *)o, a, b, c, d, tx, ty);
	}
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void DisplayObjectContainer_fields(DisplayObjectContainer *self)
{
	self->mouseChildren = true;
	self->tabChildren = true;
	AS3_STORE_FIELD(As3List *, self, self->_children, List_new());
}

bool DisplayObjectContainer_inited;
void DisplayObjectContainer_static_init(void)
{
	if (DisplayObjectContainer_inited)
		return;
	DisplayObjectContainer_inited = true;
	InteractiveObject_static_init();
}
