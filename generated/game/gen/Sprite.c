/* flash/display/Sprite.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

Any Sprite_swfAttach = {.tag = ANY_T_NULL};
Sprite *Sprite__drag;
Number Sprite__dragDX = 0;
Number Sprite__dragDY = 0;
Rectangle *Sprite__dragBounds;
Number Sprite__dragX = 0;
Number Sprite__dragY = 0;

static const GameVT Sprite_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef Sprite_gcRefs[] = {
	{(uint16_t)offsetof(Sprite, _listeners), 1},
	{(uint16_t)offsetof(Sprite, _dispatchTarget), 1},
	{(uint16_t)offsetof(Sprite, name), 0},
	{(uint16_t)offsetof(Sprite, _mask), 0},
	{(uint16_t)offsetof(Sprite, _maskOwner), 0},
	{(uint16_t)offsetof(Sprite, _parent), 0},
	{(uint16_t)offsetof(Sprite, loadedBy), 0},
	{(uint16_t)offsetof(Sprite, blendMode), 0},
	{(uint16_t)offsetof(Sprite, filters), 0},
	{(uint16_t)offsetof(Sprite, scrollRect), 0},
	{(uint16_t)offsetof(Sprite, opaqueBackground), 1},
	{(uint16_t)offsetof(Sprite, accessibilityProperties), 1},
	{(uint16_t)offsetof(Sprite, scale9Grid), 0},
	{(uint16_t)offsetof(Sprite, _clipBd), 0},
	{(uint16_t)offsetof(Sprite, _filterBd), 0},
	{(uint16_t)offsetof(Sprite, _cacheBd), 0},
	{(uint16_t)offsetof(Sprite, _ct), 0},
	{(uint16_t)offsetof(Sprite, focusRect), 1},
	{(uint16_t)offsetof(Sprite, contextMenu), 1},
	{(uint16_t)offsetof(Sprite, _children), 0},
	{(uint16_t)offsetof(Sprite, hitArea), 0},
	{(uint16_t)offsetof(Sprite, soundTransform), 1},
	{(uint16_t)offsetof(Sprite, _graphics), 0},
};
const As3Class Sprite_class = {
	"Sprite", &DisplayObjectContainer_class, (void *(*)(void))Sprite_new,
	.gvt = &Sprite_gvt,
	.gcRefs = Sprite_gcRefs,
	.gcRefCount = 23,
};

Sprite *Sprite_new(void)
{
	if (!Sprite_inited)
		Sprite_static_init();
	Sprite *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Sprite_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	Sprite_ctor(self);
	return self;
}

Graphics *Sprite_get_graphics(Sprite *self)
{
	AS3_SELF(self);
	if (self->_graphics == NULL) {
		AS3_STORE_FIELD(Graphics *, self, self->_graphics, Graphics_new());
	}
	return self->_graphics;
	return NULL;
}

/* vector drawing of the code is not known to stay: not a picture (DisplayObject.sigOf) */
Number Sprite_sigOf(Sprite *self, Number h)
{
	AS3_SELF(self);
	if (self->_graphics != NULL) {
		DisplayObject_sigBad = true;
		return h;
	}
	return SUPER(DisplayObjectContainer_sigOf((DisplayObjectContainer *)self, h));
	return NAN;
}

As3List *Sprite_contentRect(Sprite *self)
{
	AS3_SELF(self);
	return ((self->_graphics == NULL) ? NULL : Graphics_bounds((Graphics *)self->_graphics));
	return NULL;
}

void Sprite_drawContent(Sprite *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	AS3_SELF(self);
	if ((self->_graphics == NULL) || !(Graphics_hasPaths((Graphics *)self->_graphics))) {
		return;
	}
	SUPER(DisplayObject_drawContent((DisplayObject *)self, target, m, ct));
}

void Sprite_renderContent(Sprite *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	BitmapData *_t1;
	As3List *_t2;
	AS3_SELF(self);
	if (self->_graphics != NULL) {
		_t1 = target, _t2 = ((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), DisplayObject_matrixToArr(m, (*((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), &DisplayObject__gM)))), Graphics_render((Graphics *)self->_graphics, _t1, _t2, ((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), DisplayObject_ctToArr(ct, (*((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), &DisplayObject__gCT)))));
	}
}

bool Sprite_contentHitTest(Sprite *self, Number lx, Number ly)
{
	AS3_SELF(self);
	return ((self->_graphics != NULL) && Graphics_hitTestLocal((Graphics *)self->_graphics, lx, ly));
	return false;
}

bool Sprite_pixelContent(Sprite *self)
{
	AS3_SELF(self);
	return ((self->_graphics != NULL) && Graphics_hasPaths((Graphics *)self->_graphics));
	return false;
}

bool Sprite_contentRecordable(Sprite *self, BitmapData *target, Matrix *m, ColorTransform *ct)
{
	BitmapData *_t1;
	As3List *_t2;
	AS3_SELF(self);
	return ((self->_graphics != NULL) && (_t1 = target, _t2 = ((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), DisplayObject_matrixToArr(m, (*((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), &DisplayObject__gM)))), Graphics_recordableOn((Graphics *)self->_graphics, _t1, _t2, ((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), DisplayObject_ctToArr(ct, (*((DisplayObject_inited ? (void)0 : DisplayObject_static_init()), &DisplayObject__gCT)))))));
	return false;
}

int32_t Sprite_contentCacheKey(Sprite *self)
{
	AS3_SELF(self);
	return ((self->_graphics != NULL) ? Graphics_contentKey((Graphics *)self->_graphics) : (-1));
	return 0;
}

/* ADAPTATION: Flash moves the dragged sprite as the pointer moves. Here it moves at startDrag and once a frame */
/* (Stage.enterFrame, before the frame's scripts and events), where the pointer is then. */
void Sprite_startDrag(Sprite *self, bool lockCenter, Any bounds)
{
	Point *p = NULL;
	AS3_SELF(self);
	Sprite__drag = self;
	Sprite__dragBounds = ((Rectangle *)((void *)any_to_obj(bounds)));
	Sprite__dragDX = 0;
	Sprite__dragDY = 0;
	p = Sprite__dragPointer((Sprite *)self);
	if (!lockCenter && (p != NULL)) {
		Sprite__dragDX = (p->x - self->x);
		Sprite__dragDY = (p->y - self->y);
	}
	Sprite__dragX = self->x;
	Sprite__dragY = self->y;
	Sprite_followDrag();
}

/* (Flash ends the drag whichever sprite it is called on) */
void Sprite_stopDrag(Sprite *self)
{
	AS3_SELF(self);
	Sprite__drag = NULL;
	Sprite__dragBounds = NULL;
}

/* the pointer in the dragged sprite's parent, null when it is off the stage (a touch screen before its first touch) */
Point *Sprite__dragPointer(Sprite *self)
{
	Point *p = NULL;
	AS3_SELF(self);
	if ((DisplayObject_pointerX <= (-10000)) || (DisplayObject_pointerY <= (-10000))) {
		return NULL;
	}
	p = Point_alloc(DisplayObject_pointerX, DisplayObject_pointerY);
	return ((DisplayObject_get_parent((DisplayObject *)self) != NULL) ? DisplayObject_globalToLocal((DisplayObject *)(DisplayObject_get_parent((DisplayObject *)self)), p) : p);
	return NULL;
}

void Sprite_followDrag(void)
{
	Sprite *s = NULL;
	Point *p = NULL;
	Number nx = NAN;
	Number ny = NAN;
	Rectangle *r = NULL;
	s = Sprite__drag;
	if (s == NULL) {
		return;
	}
	p = Sprite__dragPointer((Sprite *)s);
	if (p == NULL) {
		return;
	}
	Sprite__dragDX -= (AS3_NN(Sprite *, s)->x - Sprite__dragX);
	Sprite__dragDY -= (AS3_NN(Sprite *, s)->y - Sprite__dragY);
	nx = (p->x - Sprite__dragDX);
	ny = (p->y - Sprite__dragDY);
	r = Sprite__dragBounds;
	if (r != NULL) {
		nx = Math_max(Math_min(Rectangle_get_left(r), Rectangle_get_right(r)), Math_min(nx, Math_max(Rectangle_get_left(r), Rectangle_get_right(r))));
		ny = Math_max(Math_min(Rectangle_get_top(r), Rectangle_get_bottom(r)), Math_min(ny, Math_max(Rectangle_get_top(r), Rectangle_get_bottom(r))));
	}
	if (AS3_NN(Sprite *, s)->x != nx) {
		AS3_NN(Sprite *, s)->x = nx;
	}
	if (AS3_NN(Sprite *, s)->y != ny) {
		AS3_NN(Sprite *, s)->y = ny;
	}
	Sprite__dragX = AS3_NN(Sprite *, s)->x;
	Sprite__dragY = AS3_NN(Sprite *, s)->y;
}

void Sprite_ctor(Sprite *self)
{
	SUPER(DisplayObjectContainer_ctor((DisplayObjectContainer *)self));
	if (!any_is_null(Sprite_swfAttach)) {
		any_callv(Sprite_swfAttach, 1, (Any[]){any_obj(self)});
	}
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Sprite_fields(Sprite *self)
{
	self->buttonMode = false;
	self->useHandCursor = true;
	self->soundTransform = ANY_NULL;
}

bool Sprite_inited;
void Sprite_static_init(void)
{
	if (Sprite_inited)
		return;
	Sprite_inited = true;
	DisplayObjectContainer_static_init();
}
