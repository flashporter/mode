/* flash/display/DisplayObjectContainer.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT DisplayObjectContainer_gvt = {
	.DisplayObject_contentRect = (void *)DisplayObject_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)DisplayObject_renderContent,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)DisplayObject_contentCacheKey,
	.DisplayObject_pixelContent = (void *)DisplayObject_pixelContent,
	.DisplayObject_contentRecordable = (void *)DisplayObject_contentRecordable,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
const As3Class DisplayObjectContainer_class = {
	"DisplayObjectContainer", &InteractiveObject_class, (void *(*)(void))DisplayObjectContainer_new,
	.gvt = &DisplayObjectContainer_gvt,
};

DisplayObjectContainer *DisplayObjectContainer_new(void)
{
	if (!DisplayObjectContainer_inited)
		DisplayObjectContainer_static_init();
	DisplayObjectContainer *self = as3_alloc_obj(sizeof *self);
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
	return (int32_t)(AS3_NN(As3List *, self->_children)->length);
	return 0;
}

/* The object a mouse event at stage point (x, y) goes to (the platform asks the Stage): the */
/* top-most visible object there, from the last child down; a picture without mouse events of its */
/* own (Bitmap, Shape) gives its container; mouseChildren = false makes the container the target; */
/* a target with mouseEnabled = false passes it to its parent. null: nothing here (the Stage). */
InteractiveObject *DisplayObjectContainer_mouseTargetAt(DisplayObjectContainer *self, Number x, Number y)
{
	int32_t i = 0;
	DisplayObject *c = NULL;
	Number qx = NAN;
	Number qy = NAN;
	Point *at = NULL;
	Point *moved = NULL;
	InteractiveObject *hit = NULL;
	InteractiveObject *inner = NULL;
	AS3_SELF(self);
	for (i = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, self->_children)->length) - 1)); i >= 0; i--) {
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
		if ((DisplayObject_get_mask(c) != NULL) && !(DisplayObject_hitTestPoint((DisplayObject *)(DisplayObject_get_mask(c)), x, y, false))) {
			continue;
		}
		hit = NULL;
		if (as3_is((void *)c, &DisplayObjectContainer_class)) {
			inner = DisplayObjectContainer_mouseTargetAt((DisplayObjectContainer *)((DisplayObjectContainer *)as3_cast((void *)c, &DisplayObjectContainer_class)), qx, qy);
			if (inner != NULL) {
				hit = (AS3_NN(DisplayObjectContainer *, ((DisplayObjectContainer *)as3_cast((void *)c, &DisplayObjectContainer_class)))->mouseChildren ? inner : (InteractiveObject *)((DisplayObjectContainer *)as3_cast((void *)c, &DisplayObjectContainer_class)));
			}
		} else if (DisplayObject_mouseHitTest((DisplayObject *)c, qx, qy)) {
			hit = (as3_is((void *)c, &InteractiveObject_class) ? ((InteractiveObject *)as3_cast((void *)c, &InteractiveObject_class)) : (InteractiveObject *)self);
		}
		while ((hit != NULL) && !(AS3_NN(InteractiveObject *, hit)->mouseEnabled)) {
			hit = (InteractiveObject *)DisplayObject_get_parent((DisplayObject *)hit);
		}
		if (hit != NULL) {
			return hit;
		}
	}
	/* the container's own drawing (a Sprite's graphics) */
	return (InteractiveObject *)((DisplayObject_hitTestPoint((DisplayObject *)self, x, y, false) && self->mouseEnabled) ? self : NULL);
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
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, self->_children)->length); i++) {
		c = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, i), List_getObj(self->_children, i), &DisplayObject_class);
		if (DisplayObject_hitTestPoint((DisplayObject *)c, point->x, point->y, false)) {
			List_push(AS3_NN(As3List *, out), any_obj(c));
		}
		if (as3_is((void *)c, &DisplayObjectContainer_class)) {
			out = List_concat(AS3_NN(As3List *, out), any_obj(DisplayObjectContainer_getObjectsUnderPoint((DisplayObjectContainer *)((DisplayObjectContainer *)as3_cast((void *)c, &DisplayObjectContainer_class)), point)));
		}
	}
	return out;
	return NULL;
}

/* the document class joins the stage while it is made (DisplayObject.adoptingStage): no events */
void DisplayObjectContainer_adoptDocument(DisplayObjectContainer *self, DisplayObject *child)
{
	AS3_SELF(self);
	List_push(AS3_NN(As3List *, self->_children), any_obj(child));
	AS3_STORE_FIELD(DisplayObjectContainer *, AS3_NN(DisplayObject *, child), AS3_NN(DisplayObject *, child)->_parent, self);
}

DisplayObject *DisplayObjectContainer_addChild(DisplayObjectContainer *self, DisplayObject *child)
{
	int32_t at = 0;
	AS3_SELF(self);
	at = (int32_t)(AS3_NN(As3List *, self->_children)->length);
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
		if ((index_ < 0) || ((int64_t)index_ >= (int64_t)(AS3_NN(As3List *, self->_children)->length))) {
			as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
		}
		List_spliceDrop(AS3_NN(As3List *, self->_children), List_indexOf(AS3_NN(As3List *, self->_children), any_obj(child)), 1, NULL);
		List_spliceDrop(AS3_NN(As3List *, self->_children), index_, 0, LIST(any_obj(child)));
		return child;
	}
	if ((index_ < 0) || ((int64_t)index_ > (int64_t)(AS3_NN(As3List *, self->_children)->length))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	if (AS3_NN(DisplayObject *, child)->_parent != NULL) {
		DisplayObjectContainer_removeChild((DisplayObjectContainer *)(AS3_NN(DisplayObject *, child)->_parent), child);
	}
	List_spliceDrop(AS3_NN(As3List *, self->_children), index_, 0, LIST(any_obj(child)));
	AS3_STORE_FIELD(DisplayObjectContainer *, AS3_NN(DisplayObject *, child), AS3_NN(DisplayObject *, child)->_parent, self);
	EventDispatcher_dispatchEvent((EventDispatcher *)child, Event_new(Event_ADDED, true, false));
	/* an ADDED listener may have moved the child: off the stage it gets no ADDED_TO_STAGE, and */
	/* moved to another container that one's addChild sent it already (audit EKT-08, 2026-11-25) */
	if ((AS3_NN(DisplayObject *, child)->_parent == self) && (DisplayObject_get_stage((DisplayObject *)self) != NULL)) {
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
	EventDispatcher_dispatchEvent((EventDispatcher *)o, Event_new(type, false, false));
	c = AS3_AS((void *)o, DisplayObjectContainer);
	if (c == NULL) {
		return;
	}
	now = List_slice(AS3_NN(As3List *, AS3_NN(DisplayObjectContainer *, c)->_children), 0, 16777215);
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, now)->length); i++) {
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
	if ((index_ < 0) || ((int64_t)index_ >= (int64_t)(AS3_NN(As3List *, self->_children)->length))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	child = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, index_), List_getObj(self->_children, index_), &DisplayObject_class);
	EventDispatcher_dispatchEvent((EventDispatcher *)child, Event_new(Event_REMOVED, true, false));
	if (DisplayObject_get_stage((DisplayObject *)self) != NULL) {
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
	int32_t i = 0;
	AS3_SELF(self);
	if (endIndex == 2147483647) {
		endIndex = (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, self->_children)->length) - 1));
	}
	if (((int64_t)(AS3_NN(As3List *, self->_children)->length) == (int64_t)0) && (beginIndex == 0)) {
		return;
	}
	if (((beginIndex < 0) || (endIndex < beginIndex)) || ((int64_t)endIndex >= (int64_t)(AS3_NN(As3List *, self->_children)->length))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	for (i = endIndex; i >= beginIndex; i--) {
		DisplayObjectContainer_removeChildAt((DisplayObjectContainer *)self, i);
	}
}

DisplayObject *DisplayObjectContainer_getChildAt(DisplayObjectContainer *self, int32_t index_)
{
	AS3_SELF(self);
	if ((index_ < 0) || ((int64_t)index_ >= (int64_t)(AS3_NN(As3List *, self->_children)->length))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	return AS3_ITEM_TO(DisplayObject *, List_get(self->_children, index_), List_getObj(self->_children, index_), &DisplayObject_class);
	return NULL;
}

DisplayObject *DisplayObjectContainer_getChildByName(DisplayObjectContainer *self, const char *name)
{
	int32_t i = 0;
	AS3_SELF(self);
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, self->_children)->length); i++) {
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
	if ((index_ < 0) || ((int64_t)index_ >= (int64_t)(AS3_NN(As3List *, self->_children)->length))) {
		as3_throw(any_obj(RangeError_new("Error #2006: The supplied index is out of bounds.", 2006)));
	}
	List_spliceDrop(AS3_NN(As3List *, self->_children), i, 1, NULL);
	List_spliceDrop(AS3_NN(As3List *, self->_children), index_, 0, LIST(any_obj(child)));
}

void DisplayObjectContainer_swapChildrenAt(DisplayObjectContainer *self, int32_t index1, int32_t index2)
{
	DisplayObject *t = NULL;
	AS3_SELF(self);
	if ((((index1 < 0) || ((int64_t)index1 >= (int64_t)(AS3_NN(As3List *, self->_children)->length))) || (index2 < 0)) || ((int64_t)index2 >= (int64_t)(AS3_NN(As3List *, self->_children)->length))) {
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

void DisplayObjectContainer_renderTree(DisplayObjectContainer *self, BitmapData *target, As3List *m, As3List *ct)
{
	int32_t i = 0;
	DisplayObject *c = NULL;
	BitmapData *_t1;
	As3List *_t2;
	BitmapData *_t3;
	As3List *_t4;
	AS3_SELF(self);
	DisplayObject_drawContent((DisplayObject *)self, target, m, ct);
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, self->_children)->length); i++) {
		c = AS3_ITEM_TO(DisplayObject *, List_get(self->_children, i), List_getObj(self->_children, i), &DisplayObject_class);
		if ((!(AS3_NN(DisplayObject *, c)->visible) || (AS3_NN(DisplayObject *, c)->alpha <= 0)) || DisplayObject_isMaskObject((DisplayObject *)c)) {
			continue;
		}
		/* an object that is another's mask is not drawn itself (Flash) */
		if ((AS3_NN(DisplayObject *, c)->scrollRect != NULL) || (DisplayObject_get_mask(c) != NULL)) {
			_t1 = target, _t2 = DisplayObject_matrixIn((DisplayObject *)c, m), DisplayObject_renderClipped((DisplayObject *)c, _t1, _t2, DisplayObject_childCT((DisplayObject *)c, ct));
		} else {
			_t3 = target, _t4 = DisplayObject_matrixIn((DisplayObject *)c, m), V_DisplayObject_renderTree(c, _t3, _t4, DisplayObject_childCT((DisplayObject *)c, ct));
		}
	}
}

/* the content and every child (DisplayObject: bounds without Arrays) */
void DisplayObjectContainer_addBounds(DisplayObjectContainer *self, Number a, Number b, Number c, Number d, Number tx, Number ty)
{
	int32_t i = 0;
	DisplayObject *o = NULL;
	AS3_SELF(self);
	SUPER(DisplayObject_addBounds((DisplayObject *)self, a, b, c, d, tx, ty));
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, self->_children)->length); i++) {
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
