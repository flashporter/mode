/* flash/display3D/Context3D.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */

static const GameVT Context3D_gvt = {
	.EventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.EventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.EventDispatcher_eventParent = (void *)EventDispatcher_eventParent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef Context3D_gcRefs[] = {
	{(uint16_t)offsetof(Context3D, _listeners), 1},
	{(uint16_t)offsetof(Context3D, _dispatchTarget), 1},
	{(uint16_t)offsetof(Context3D, stage3D), 0},
	{(uint16_t)offsetof(Context3D, backBuffer), 0},
	{(uint16_t)offsetof(Context3D, renderTarget), 0},
	{(uint16_t)offsetof(Context3D, currentProgram), 0},
	{(uint16_t)offsetof(Context3D, vertexConstants), 0},
	{(uint16_t)offsetof(Context3D, fragmentConstants), 0},
	{(uint16_t)offsetof(Context3D, attributeBuffers), 0},
	{(uint16_t)offsetof(Context3D, attributeOffsets), 0},
	{(uint16_t)offsetof(Context3D, attributeFormats), 0},
	{(uint16_t)offsetof(Context3D, textures), 0},
	{(uint16_t)offsetof(Context3D, scissor), 0},
};
const As3Class Context3D_class = {
	"Context3D", &EventDispatcher_class, NULL,
	.gvt = &Context3D_gvt,
	.gcRefs = Context3D_gcRefs,
	.gcRefCount = 13,
};

Context3D *Context3D_new(Stage3D *owner)
{
	if (!Context3D_inited)
		Context3D_static_init();
	Context3D *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Context3D_class;
	EventDispatcher_fields((EventDispatcher *)self);
	Context3D_fields((Context3D *)self);
	Context3D_ctor(self, owner);
	return self;
}

void Context3D_ctor(Context3D *self, Stage3D *owner)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
	AS3_STORE_FIELD(Stage3D *, self, self->stage3D, owner);
}

void Context3D_configureBackBuffer(Context3D *self, int32_t width, int32_t height, int32_t antiAlias, bool enableDepthAndStencil, bool preserveDrawingBuffer)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(BitmapData *, self, self->backBuffer, BitmapData_new(width, height, false, 0xFF000000u));
	AS3_STORE_FIELD(BitmapData *, self, self->renderTarget, NULL);
}

void Context3D_clear(Context3D *self, Number red, Number green, Number blue, Number alpha, Number depth, uint32_t stencil, uint32_t mask)
{
	BitmapData *_t1;
	AS3_SELF(self);
	_t1 = Context3D_target((Context3D *)self), Stage3DRender_clear(_t1, red, green, blue, alpha);
}

/* ADAPTATION: the software reference draws into the bitmap that is the picture; Flash swaps */
/* the buffers here. The platform composites this bitmap into the stage picture, behind the */
/* display list, at the Stage3D's place. */
void Context3D_present(Context3D *self)
{
	AS3_SELF(self);
	dyn_callv_site(&_dx1, &Context3D_class, any_class(as3_builtin_class("Stage3DRender")), "present", 3, (Any[]){any_obj(self->backBuffer), any_num(((self->stage3D != NULL) ? AS3_NN(Stage3D *, self->stage3D)->x : 0)), any_num(AS3_NN(Stage3D *, self->stage3D)->y)});
}

Program3D *Context3D_createProgram(Context3D *self)
{
	AS3_SELF(self);
	return Program3D_new();
	return NULL;
}

VertexBuffer3D *Context3D_createVertexBuffer(Context3D *self, int32_t numVertices, int32_t data32PerVertex, const char *bufferUsage)
{
	AS3_SELF(self);
	return VertexBuffer3D_new(numVertices, data32PerVertex);
	return NULL;
}

IndexBuffer3D *Context3D_createIndexBuffer(Context3D *self, int32_t numIndices, const char *bufferUsage)
{
	AS3_SELF(self);
	return IndexBuffer3D_new(numIndices);
	return NULL;
}

Texture *Context3D_createTexture(Context3D *self, int32_t width, int32_t height, const char *format, bool optimizeForRenderToTexture, int32_t streamingLevels)
{
	AS3_SELF(self);
	return Texture_new(width, height, format);
	return NULL;
}

void Context3D_setProgram(Context3D *self, Program3D *program)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(Program3D *, self, self->currentProgram, program);
}

void Context3D_setProgramConstantsFromVector(Context3D *self, const char *programType, int32_t firstRegister, As3List *data, int32_t numRegisters)
{
	int32_t registers = 0;
	As3List *constants = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	registers = ((numRegisters < 0) ? AS3_INT(((Number)(AS3_NN(As3List *, data)->length) / 4)) : numRegisters);
	constants = (as3_streq(programType, Context3DProgramType_VERTEX) ? self->vertexConstants : self->fragmentConstants);
	for (i = 0; i < ((Number)registers * 4); i++) {
		if (((((Number)firstRegister * 4) + i) < AS3_NN(As3List *, constants)->length) && ((int64_t)i < (int64_t)(AS3_NN(As3List *, data)->length))) {
			List_set(constants, AS3_INT((((Number)firstRegister * 4) + i)), any_num(any_to_num(List_get(data, i))));
		}
	}
}

void Context3D_setProgramConstantsFromMatrix(Context3D *self, const char *programType, int32_t firstRegister, Matrix3D *matrix, bool transposedMatrix)
{
	As3List *constants = NULL;
	As3List *data = NULL;
	int32_t i = 0;
	int32_t j = 0;
	Number _t1;
	AS3_SELF(self);
	constants = (as3_streq(programType, Context3DProgramType_VERTEX) ? self->vertexConstants : self->fragmentConstants);
	data = Matrix3D_get_rawData(matrix);
	for (i = 0; i < 16; i++) {
		j = AS3_INT((transposedMatrix ? (_t1 = ((as3_mod(i, 4)) * 4), (_t1 + AS3_INT(((Number)i / 4)))) : i));
		if ((((Number)firstRegister * 4) + i) < AS3_NN(As3List *, constants)->length) {
			List_set(constants, AS3_INT((((Number)firstRegister * 4) + i)), any_num(any_to_num(List_get(data, j))));
		}
	}
}

void Context3D_setVertexBufferAt(Context3D *self, int32_t index_, VertexBuffer3D *buffer, int32_t bufferOffset, const char *format)
{
	AS3_SELF(self);
	List_set(self->attributeBuffers, index_, any_obj(buffer));
	List_set(self->attributeOffsets, index_, any_num(bufferOffset));
	List_set(self->attributeFormats, index_, any_num((as3_streq(format, Context3DVertexBufferFormat_FLOAT_1) ? 1 : (as3_streq(format, Context3DVertexBufferFormat_FLOAT_2) ? 2 : (as3_streq(format, Context3DVertexBufferFormat_FLOAT_3) ? 3 : 4)))));
}

void Context3D_setTextureAt(Context3D *self, int32_t sampler, Texture *texture)
{
	AS3_SELF(self);
	List_set(self->textures, sampler, any_obj(texture));
}

void Context3D_setBlendFactors(Context3D *self, const char *sourceFactor, const char *destinationFactor)
{
	AS3_SELF(self);
	self->blendSource = Context3D_blendNumber(sourceFactor);
	self->blendDestination = Context3D_blendNumber(destinationFactor);
}

int32_t Context3D_blendNumber(const char *factor)
{
	int _s1;
	const char *_t2;
	_t2 = factor;
	_s1 = as3_streq(_t2, Context3DBlendFactor_ZERO) ? 0 : as3_streq(_t2, Context3DBlendFactor_SOURCE_COLOR) ? 1 : as3_streq(_t2, Context3DBlendFactor_ONE_MINUS_SOURCE_COLOR) ? 2 : as3_streq(_t2, Context3DBlendFactor_SOURCE_ALPHA) ? 3 : as3_streq(_t2, Context3DBlendFactor_ONE_MINUS_SOURCE_ALPHA) ? 4 : as3_streq(_t2, Context3DBlendFactor_DESTINATION_ALPHA) ? 5 : as3_streq(_t2, Context3DBlendFactor_ONE_MINUS_DESTINATION_ALPHA) ? 6 : as3_streq(_t2, Context3DBlendFactor_DESTINATION_COLOR) ? 7 : as3_streq(_t2, Context3DBlendFactor_ONE_MINUS_DESTINATION_COLOR) ? 8 : 9;
	switch (_s1) {
	case 0:
		return 0;
	case 1:
		return 2;
	case 2:
		return 3;
	case 3:
		return 4;
	case 4:
		return 5;
	case 5:
		return 6;
	case 6:
		return 7;
	case 7:
		return 8;
	case 8:
		return 9;
	case 9:
		return 1;
		;
	}
	/* ONE */
	return 0;
}

/* ADAPTATION: no depth buffer in the software reference yet (the draw order is the depth */
/* order); the state is kept for when one exists. */
void Context3D_setDepthTest(Context3D *self, bool depthMask, const char *passCompareMode)
{
	AS3_SELF(self);
}

void Context3D_setCulling(Context3D *self, const char *triangleFaceToCull)
{
	AS3_SELF(self);
	self->cullFace = (as3_streq(triangleFaceToCull, Context3DTriangleFace_FRONT) ? 1 : (as3_streq(triangleFaceToCull, Context3DTriangleFace_BACK) ? 2 : (as3_streq(triangleFaceToCull, Context3DTriangleFace_FRONT_AND_BACK) ? 3 : 0)));
}

void Context3D_setScissorRectangle(Context3D *self, Rectangle *rectangle)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(Rectangle *, self, self->scissor, rectangle);
}

void Context3D_drawTriangles(Context3D *self, IndexBuffer3D *indexBuffer, int32_t firstIndex, int32_t numTriangles)
{
	As3List *buffers = NULL;
	As3List *offsets = NULL;
	As3List *formats = NULL;
	As3List *strides = NULL;
	As3List *textureData = NULL;
	int32_t i = 0;
	VertexBuffer3D *buffer = NULL;
	Texture *texture = NULL;
	BitmapData *_t1;
	As3Bytes *_t2;
	As3Bytes *_t3;
	As3List *_t4;
	As3List *_t5;
	As3List *_t6;
	As3List *_t7;
	As3List *_t8;
	As3List *_t9;
	As3List *_t10;
	As3List *_t11;
	int32_t _t12;
	int32_t _t13;
	int32_t _t14;
	int32_t _t15;
	int32_t _t16;
	int32_t _t17;
	int32_t _t18;
	int32_t _t19;
	AS3_SELF(self);
	if (((Context3D_target((Context3D *)self) == NULL) || (self->currentProgram == NULL)) || (indexBuffer == NULL)) {
		return;
	}
	buffers = List_new();
	offsets = List_new();
	formats = List_new();
	strides = List_new();
	textureData = List_new();
	for (i = 0; i < 8; i++) {
		buffer = AS3_ITEM_TO(VertexBuffer3D *, List_get(self->attributeBuffers, i), List_getObj(self->attributeBuffers, i), &VertexBuffer3D_class);
		List_set(buffers, i, any_obj(((buffer == NULL) ? NULL : AS3_NN(VertexBuffer3D *, buffer)->data)));
		List_set(offsets, i, ((buffer == NULL) ? any_num(0) : List_get(self->attributeOffsets, i)));
		List_set(formats, i, ((buffer == NULL) ? any_num(0) : List_get(self->attributeFormats, i)));
		List_set(strides, i, any_num(((buffer == NULL) ? 0 : AS3_NN(VertexBuffer3D *, buffer)->data32PerVertex)));
		texture = AS3_ITEM_TO(Texture *, List_get(self->textures, i), List_getObj(self->textures, i), &Texture_class);
		List_set(textureData, i, any_obj(((texture == NULL) ? NULL : AS3_NN(Texture *, texture)->bitmapData)));
	}
	_t1 = Context3D_target((Context3D *)self), _t2 = AS3_NN(Program3D *, self->currentProgram)->vertexCode, _t3 = AS3_NN(Program3D *, self->currentProgram)->fragmentCode, _t4 = buffers, _t5 = offsets, _t6 = formats, _t7 = strides, _t8 = self->vertexConstants, _t9 = self->fragmentConstants, _t10 = textureData, _t11 = AS3_NN(IndexBuffer3D *, indexBuffer)->data, _t12 = firstIndex, _t13 = numTriangles, _t14 = self->blendSource, _t15 = self->blendDestination, _t16 = self->cullFace, _t17 = ((self->scissor == NULL) ? (-1) : AS3_INT(self->scissor->x)), _t18 = ((self->scissor == NULL) ? (-1) : AS3_INT(self->scissor->y)), _t19 = ((self->scissor == NULL) ? (-1) : AS3_INT(self->scissor->width)), Stage3DRender_drawTriangles(_t1, _t2, _t3, _t4, _t5, _t6, _t7, _t8, _t9, _t10, _t11, _t12, _t13, _t14, _t15, _t16, _t17, _t18, _t19, ((self->scissor == NULL) ? (-1) : AS3_INT(self->scissor->height)));
}

void Context3D_setRenderToTexture(Context3D *self, Texture *texture, bool enableDepthAndStencil, int32_t antiAlias, int32_t surfaceSelector)
{
	Texture *_t1;
	AS3_SELF(self);
	if (texture == NULL) {
		return;
	}
	if (AS3_NN(Texture *, texture)->bitmapData == NULL) {
		_t1 = texture, AS3_STORE_FIELD(BitmapData *, AS3_NN(Texture *, _t1), AS3_NN(Texture *, _t1)->bitmapData, BitmapData_new(AS3_NN(Texture *, texture)->width, AS3_NN(Texture *, texture)->height, true, 0));
	}
	AS3_STORE_FIELD(BitmapData *, self, self->renderTarget, AS3_NN(Texture *, texture)->bitmapData);
}

void Context3D_setRenderToBackBuffer(Context3D *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(BitmapData *, self, self->renderTarget, NULL);
}

/* the bitmap this context draws into: the back buffer, or a texture being rendered to */
BitmapData *Context3D_target(Context3D *self)
{
	AS3_SELF(self);
	return ((self->renderTarget != NULL) ? self->renderTarget : self->backBuffer);
	return NULL;
}

void Context3D_drawToBitmapData(Context3D *self, BitmapData *destination)
{
	const BitmapData *_t1;
	Rectangle _t2;
	AS3_SELF(self);
	if ((self->backBuffer == NULL) || (destination == NULL)) {
		return;
	}
	_t1 = (const BitmapData *)self->backBuffer, _t2 = (*Rectangle_alloc(0, 0, self->backBuffer->width, self->backBuffer->height)), BitmapData_copyPixels((BitmapData *)destination, _t1, _t2, (*Point_alloc(0, 0)), false);
}

const char *Context3D_get_driverInfo(Context3D *self)
{
	AS3_SELF(self);
	return "FlashPorter Stage3D software reference";
	return NULL;
}

void Context3D_dispose(Context3D *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(BitmapData *, self, self->backBuffer, NULL);
	AS3_STORE_FIELD(BitmapData *, self, self->renderTarget, NULL);
	AS3_STORE_FIELD(Program3D *, self, self->currentProgram, NULL);
	AS3_STORE_FIELD(As3List *, self, self->textures, List_new());
	AS3_STORE_FIELD(As3List *, self, self->attributeBuffers, List_new());
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Context3D_fields(Context3D *self)
{
	self->enableErrorChecking = false;
	AS3_STORE_FIELD(As3List *, self, self->vertexConstants, Vector_make(List_filled(AS3_INT(((Number)128 * 4)), any_num(0)), false));
	AS3_STORE_FIELD(As3List *, self, self->fragmentConstants, Vector_make(List_filled(AS3_INT(((Number)64 * 4)), any_num(0)), false));
	AS3_STORE_FIELD(As3List *, self, self->attributeBuffers, List_new());
	AS3_STORE_FIELD(As3List *, self, self->attributeOffsets, List_new());
	AS3_STORE_FIELD(As3List *, self, self->attributeFormats, List_new());
	AS3_STORE_FIELD(As3List *, self, self->textures, List_new());
	self->blendSource = 1;
	self->blendDestination = 0;
	self->cullFace = 2;
}

bool Context3D_inited;
void Context3D_static_init(void)
{
	if (Context3D_inited)
		return;
	Context3D_inited = true;
	EventDispatcher_static_init();
}
