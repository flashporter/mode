/* org/flixel/FlxGroup.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

int32_t FlxGroup_ASCENDING = (-1);
int32_t FlxGroup_DESCENDING = 1;

static const GameVT FlxGroup_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)FlxGroup_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
};
static const As3GcRef FlxGroup_gcRefs[] = {
	{(uint16_t)offsetof(FlxGroup, cameras), 0},
	{(uint16_t)offsetof(FlxGroup, members), 0},
	{(uint16_t)offsetof(FlxGroup, _sortIndex), 0},
};
const As3Class FlxGroup_class = {
	"FlxGroup", &FlxBasic_class, NULL,
	.gvt = &FlxGroup_gvt,
	.gcRefs = FlxGroup_gcRefs,
	.gcRefCount = 3,
};

FlxGroup *FlxGroup_new(uint32_t MaxSize)
{
	FlxGroup *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxGroup_class;
	self->length = NAN;
	FlxGroup_ctor(self, MaxSize);
	return self;
}

/**
 * Constructor
 */
void FlxGroup_ctor(FlxGroup *self, uint32_t MaxSize)
{
	SUPER(FlxBasic_ctor((FlxBasic *)self));
	AS3_STORE_FIELD(As3List *, self, self->members, List_new());
	self->length = 0;
	self->_maxSize = MaxSize;
	self->_marker = 0;
	AS3_STORE_FIELD(const char *, self, self->_sortIndex, NULL);
}

/**
 * Override this function to handle any deleting or "shutdown" type operations you might need,
 * such as removing traditional Flash children like Sprite objects.
 */
void FlxGroup_destroy(FlxGroup *self)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if (self->members != NULL) {
		i = 0;
		while (i < self->length) {
			basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
			if (basic != NULL) {
				V_FlxBasic_destroy(basic);
			}
		}
		List_setLength(self->members, 0, ANY_UNDEF);
		AS3_STORE_FIELD(As3List *, self, self->members, NULL);
	}
	AS3_STORE_FIELD(const char *, self, self->_sortIndex, NULL);
}

/**
 * Just making sure we don't increment the active objects count.
 */
void FlxGroup_preUpdate(FlxGroup *self)
{
	AS3_SELF(self);
}

/**
 * Automatically goes through and calls update on everything you added.
 */
void FlxGroup_update(FlxGroup *self)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if ((((basic != NULL)) && AS3_NN(FlxBasic *, basic)->exists) && AS3_NN(FlxBasic *, basic)->active) {
			V_FlxBasic_preUpdate(basic);
			V_FlxBasic_update(basic);
			V_FlxBasic_postUpdate(basic);
		}
	}
}

/**
 * Automatically goes through and calls render on everything you added.
 */
void FlxGroup_draw(FlxGroup *self)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if ((((basic != NULL)) && AS3_NN(FlxBasic *, basic)->exists) && AS3_NN(FlxBasic *, basic)->visible) {
			V_FlxBasic_draw(basic);
		}
	}
}

/**
 * The maximum capacity of this group.  Default is 0, meaning no max capacity, and the group can just grow.
 */
uint32_t FlxGroup_get_maxSize(FlxGroup *self)
{
	AS3_SELF(self);
	return self->_maxSize;
	return 0;
}

/**
 * @private
 */
void FlxGroup_set_maxSize(FlxGroup *self, uint32_t Size)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	self->_maxSize = Size;
	if (self->_marker >= self->_maxSize) {
		self->_marker = 0;
	}
	if (((((int64_t)self->_maxSize == (int64_t)0)) || ((self->members == NULL))) || ((self->_maxSize >= AS3_NN(As3List *, self->members)->length))) {
		return;
	}
	/* If the max size has shrunk, we need to get rid of some objects */
	i = self->_maxSize;
	l = AS3_NN(As3List *, self->members)->length;
	while (i < l) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if (basic != NULL) {
			V_FlxBasic_destroy(basic);
		}
	}
	self->length = (Number)(List_setLength(self->members, self->_maxSize, ANY_UNDEF));
}

/**
 * Adds a new <code>FlxBasic</code> subclass (FlxBasic, FlxSprite, Enemy, etc) to the group.
 * FlxGroup will try to replace a null member of the array first.
 * Failing that, FlxGroup will add it to the end of the member array,
 * assuming there is room for it, and doubling the size of the array if necessary.
 *
 * <p>WARNING: If the group has a maxSize that has already been met,
 * the object will NOT be added to the group!</p>
 *
 * @param	Object		The object you want to add to the group.
 *
 * @return	The same <code>FlxBasic</code> object that was passed in.
 */
FlxBasic *FlxGroup_add(FlxGroup *self, FlxBasic *Object)
{
	uint32_t i = 0;
	uint32_t l = 0;
	AS3_SELF(self);
	/* Don't bother adding an object twice. */
	if (List_indexOf(AS3_NN(As3List *, self->members), any_obj(Object)) >= 0) {
		return Object;
	}
	/* First, look for a null entry where we can add the object. */
	i = 0;
	l = AS3_NN(As3List *, self->members)->length;
	while (i < l) {
		if (any_is_null(List_get(self->members, (int32_t)(i)))) {
			List_set(self->members, (int32_t)(i), any_obj(Object));
			if (i >= self->length) {
				self->length = (Number)(((int64_t)i + 1));
			}
			return Object;
		}
		i++;
	}
	/* Failing that, expand the array (if we can) and add the object. */
	if ((int64_t)self->_maxSize > (int64_t)0) {
		if (AS3_NN(As3List *, self->members)->length >= self->_maxSize) {
			return Object;
		} else if (((Number)(AS3_NN(As3List *, self->members)->length) * 2) <= self->_maxSize) {
			List_setLength(self->members, AS3_UINT(((Number)(AS3_NN(As3List *, self->members)->length) * 2)), ANY_UNDEF);
		} else {
			List_setLength(self->members, self->_maxSize, ANY_UNDEF);
		}
	} else {
		List_setLength(self->members, AS3_UINT(((Number)(AS3_NN(As3List *, self->members)->length) * 2)), ANY_UNDEF);
	}
	/* If we made it this far, then we successfully grew the group, */
	/* and we can go ahead and add the object at the first open slot. */
	List_set(self->members, (int32_t)(i), any_obj(Object));
	self->length = (Number)(((int64_t)i + 1));
	return Object;
	return NULL;
}

/**
 * Recycling is designed to help you reuse game objects without always re-allocating or "newing" them.
 *
 * <p>If you specified a maximum size for this group (like in FlxEmitter),
 * then recycle will employ what we're calling "rotating" recycling.
 * Recycle() will first check to see if the group is at capacity yet.
 * If group is not yet at capacity, recycle() returns a new object.
 * If the group IS at capacity, then recycle() just returns the next object in line.</p>
 *
 * <p>If you did NOT specify a maximum size for this group,
 * then recycle() will employ what we're calling "grow-style" recycling.
 * Recycle() will return either the first object with exists == false,
 * or, finding none, add a new object to the array,
 * doubling the size of the array if necessary.</p>
 *
 * <p>WARNING: If this function needs to create a new object,
 * and no object class was provided, it will return null
 * instead of a valid object!</p>
 *
 * @param	ObjectClass		The class type you want to recycle (e.g. FlxSprite, EvilRobot, etc). Do NOT "new" the class in the parameter!
 *
 * @return	A reference to the object that was created.  Don't forget to cast it back to the Class you want (e.g. myObject = myGroup.recycle(myObjectClass) as myObjectClass;).
 */
FlxBasic *FlxGroup_recycle(FlxGroup *self, const void *ObjectClass)
{
	FlxBasic *basic = NULL;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	if ((int64_t)self->_maxSize > (int64_t)0) {
		if (self->length < self->_maxSize) {
			if (ObjectClass == NULL) {
				return NULL;
			}
			return FlxGroup_add((FlxGroup *)self, AS3_AS(any_to_inst(as3_newv(ObjectClass, 0, NULL)), FlxBasic));
		} else {
			basic = AS3_ITEM_TO(FlxBasic *, (_t1 = self->members, _t2 = self->_marker++, List_get(_t1, (int32_t)(_t2))), (_t1 = self->members, _t2 = self->_marker++, List_getObj(_t1, (int32_t)(_t2))), &FlxBasic_class);
			if (self->_marker >= self->_maxSize) {
				self->_marker = 0;
			}
			return basic;
		}
	} else {
		basic = FlxGroup_getFirstAvailable((FlxGroup *)self, ObjectClass);
		if (basic != NULL) {
			return basic;
		}
		if (ObjectClass == NULL) {
			return NULL;
		}
		return FlxGroup_add((FlxGroup *)self, AS3_AS(any_to_inst(as3_newv(ObjectClass, 0, NULL)), FlxBasic));
	}
	return NULL;
}

/**
 * Removes an object from the group.
 *
 * @param	Object	The <code>FlxBasic</code> you want to remove.
 * @param	Splice	Whether the object should be cut from the array entirely or not.
 *
 * @return	The removed object.
 */
FlxBasic *FlxGroup_remove(FlxGroup *self, FlxBasic *Object, bool Splice)
{
	int32_t index_ = 0;
	AS3_SELF(self);
	index_ = List_indexOf(AS3_NN(As3List *, self->members), any_obj(Object));
	if (((index_ < 0)) || (((int64_t)index_ >= (int64_t)(AS3_NN(As3List *, self->members)->length)))) {
		return NULL;
	}
	if (Splice) {
		List_spliceDrop(AS3_NN(As3List *, self->members), index_, 1, NULL);
		self->length--;
	} else {
		List_set(self->members, index_, any_obj(NULL));
	}
	return Object;
	return NULL;
}

/**
 * Replaces an existing <code>FlxBasic</code> with a new one.
 *
 * @param	OldObject	The object you want to replace.
 * @param	NewObject	The new object you want to use instead.
 *
 * @return	The new object.
 */
FlxBasic *FlxGroup_replace(FlxGroup *self, FlxBasic *OldObject, FlxBasic *NewObject)
{
	int32_t index_ = 0;
	AS3_SELF(self);
	index_ = List_indexOf(AS3_NN(As3List *, self->members), any_obj(OldObject));
	if (((index_ < 0)) || (((int64_t)index_ >= (int64_t)(AS3_NN(As3List *, self->members)->length)))) {
		return NULL;
	}
	List_set(self->members, index_, any_obj(NewObject));
	return NewObject;
	return NULL;
}

/**
 * Call this function to sort the group according to a particular value and order.
 * For example, to sort game objects for Zelda-style overlaps you might call
 * <code>myGroup.sort("y",ASCENDING)</code> at the bottom of your
 * <code>FlxState.update()</code> override.  To sort all existing objects after
 * a big explosion or bomb attack, you might call <code>myGroup.sort("exists",DESCENDING)</code>.
 *
 * @param	Index	The <code>String</code> name of the member variable you want to sort on.  Default value is "y".
 * @param	Order	A <code>FlxGroup</code> constant that defines the sort order.  Possible values are <code>ASCENDING</code> and <code>DESCENDING</code>.  Default value is <code>ASCENDING</code>.
 */
void FlxGroup_sort(FlxGroup *self, const char *Index, int32_t Order)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(const char *, self, self->_sortIndex, Index);
	self->_sortOrder = Order;
	List_sort(AS3_NN(As3List *, self->members), 1, any_fn(self, (void *)FlxGroup_sortHandler));
}

/**
 * Go through and set the specified variable to the specified value on all members of the group.
 *
 * @param	VariableName	The string representation of the variable name you want to modify, for example "visible" or "scrollFactor".
 * @param	Value			The value you want to assign to that variable.
 * @param	Recurse			Default value is true, meaning if <code>setAll()</code> encounters a member that is a group, it will call <code>setAll()</code> on that group rather than modifying its variable.
 */
void FlxGroup_setAll(FlxGroup *self, const char *VariableName, Any Value, bool Recurse)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if (basic != NULL) {
			if (Recurse && (as3_is((void *)basic, &FlxGroup_class))) {
				FlxGroup_setAll((FlxGroup *)(AS3_AS((void *)basic, FlxGroup)), VariableName, Value, Recurse);
			} else {
				dyn_index_set_in(NULL, any_obj(basic), any_str(VariableName), Value);
			}
		}
	}
}

/**
 * Go through and call the specified function on all members of the group.
 * Currently only works on functions that have no required parameters.
 *
 * @param	FunctionName	The string representation of the function you want to call on each object, for example "kill()" or "init()".
 * @param	Recurse			Default value is true, meaning if <code>callAll()</code> encounters a member that is a group, it will call <code>callAll()</code> on that group rather than calling the group's function.
 */
void FlxGroup_callAll(FlxGroup *self, const char *FunctionName, bool Recurse)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if (basic != NULL) {
			if (Recurse && (as3_is((void *)basic, &FlxGroup_class))) {
				FlxGroup_callAll((FlxGroup *)(AS3_AS((void *)basic, FlxGroup)), FunctionName, Recurse);
			} else {
				dyn_call_index_in(NULL, any_obj(basic), any_str(FunctionName), 0, NULL);
			}
		}
	}
}

/**
 * Call this function to retrieve the first object with exists == false in the group.
 * This is handy for recycling in general, e.g. respawning enemies.
 *
 * @param	ObjectClass		An optional parameter that lets you narrow the results to instances of this particular class.
 *
 * @return	A <code>FlxBasic</code> currently flagged as not existing.
 */
FlxBasic *FlxGroup_getFirstAvailable(FlxGroup *self, const void *ObjectClass)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if ((((basic != NULL)) && !(AS3_NN(FlxBasic *, basic)->exists)) && ((((ObjectClass == NULL)) || (as3_is_value(any_obj(basic), any_classref(ObjectClass)))))) {
			return basic;
		}
	}
	return NULL;
	return NULL;
}

/**
 * Call this function to retrieve the first index set to 'null'.
 * Returns -1 if no index stores a null object.
 *
 * @return	An <code>int</code> indicating the first null slot in the group.
 */
int32_t FlxGroup_getFirstNull(FlxGroup *self)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	uint32_t l = 0;
	AS3_SELF(self);
	i = 0;
	l = AS3_NN(As3List *, self->members)->length;
	while (i < l) {
		if (any_is_null(List_get(self->members, (int32_t)(i)))) {
			return (int32_t)(i);
		} else {
			i++;
		}
	}
	return (-1);
	return 0;
}

/**
 * Call this function to retrieve the first object with exists == true in the group.
 * This is handy for checking if everything's wiped out, or choosing a squad leader, etc.
 *
 * @return	A <code>FlxBasic</code> currently flagged as existing.
 */
FlxBasic *FlxGroup_getFirstExtant(FlxGroup *self)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if (((basic != NULL)) && AS3_NN(FlxBasic *, basic)->exists) {
			return basic;
		}
	}
	return NULL;
	return NULL;
}

/**
 * Call this function to retrieve the first object with dead == false in the group.
 * This is handy for checking if everything's wiped out, or choosing a squad leader, etc.
 *
 * @return	A <code>FlxBasic</code> currently flagged as not dead.
 */
FlxBasic *FlxGroup_getFirstAlive(FlxGroup *self)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if ((((basic != NULL)) && AS3_NN(FlxBasic *, basic)->exists) && AS3_NN(FlxBasic *, basic)->alive) {
			return basic;
		}
	}
	return NULL;
	return NULL;
}

/**
 * Call this function to retrieve the first object with dead == true in the group.
 * This is handy for checking if everything's wiped out, or choosing a squad leader, etc.
 *
 * @return	A <code>FlxBasic</code> currently flagged as dead.
 */
FlxBasic *FlxGroup_getFirstDead(FlxGroup *self)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if (((basic != NULL)) && !(AS3_NN(FlxBasic *, basic)->alive)) {
			return basic;
		}
	}
	return NULL;
	return NULL;
}

/**
 * Call this function to find out how many members of the group are not dead.
 *
 * @return	The number of <code>FlxBasic</code>s flagged as not dead.  Returns -1 if group is empty.
 */
int32_t FlxGroup_countLiving(FlxGroup *self)
{
	int32_t count = 0;
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	count = (-1);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if (basic != NULL) {
			if (count < 0) {
				count = 0;
			}
			if (AS3_NN(FlxBasic *, basic)->exists && AS3_NN(FlxBasic *, basic)->alive) {
				count++;
			}
		}
	}
	return count;
	return 0;
}

/**
 * Call this function to find out how many members of the group are dead.
 *
 * @return	The number of <code>FlxBasic</code>s flagged as dead.  Returns -1 if group is empty.
 */
int32_t FlxGroup_countDead(FlxGroup *self)
{
	int32_t count = 0;
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	count = (-1);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if (basic != NULL) {
			if (count < 0) {
				count = 0;
			}
			if (!(AS3_NN(FlxBasic *, basic)->alive)) {
				count++;
			}
		}
	}
	return count;
	return 0;
}

/**
 * Returns a member at random from the group.
 *
 * @param	StartIndex	Optional offset off the front of the array. Default value is 0, or the beginning of the array.
 * @param	Length		Optional restriction on the number of values you want to randomly select from.
 *
 * @return	A <code>FlxBasic</code> from the members list.
 */
FlxBasic *FlxGroup_getRandom(FlxGroup *self, uint32_t StartIndex, uint32_t Length)
{
	AS3_SELF(self);
	if ((int64_t)Length == (int64_t)0) {
		Length = AS3_UINT(self->length);
	}
	return AS3_AS(any_to_inst(FlxG_getRandom(self->members, StartIndex, Length)), FlxBasic);
	return NULL;
}

/**
 * Remove all instances of <code>FlxBasic</code> subclass (FlxSprite, FlxBlock, etc) from the list.
 * WARNING: does not destroy() or kill() any of these objects!
 */
void FlxGroup_clear(FlxGroup *self)
{
	AS3_SELF(self);
	self->length = (Number)(List_setLength(self->members, 0, ANY_UNDEF));
}

/**
 * Calls kill on the group's members and then on the group itself.
 */
void FlxGroup_kill(FlxGroup *self)
{
	FlxBasic *basic = NULL;
	uint32_t i = 0;
	As3List *_t1;
	uint32_t _t2;
	AS3_SELF(self);
	i = 0;
	while (i < self->length) {
		basic = AS3_AS(any_to_inst((_t1 = self->members, _t2 = i++, List_get(_t1, (int32_t)(_t2)))), FlxBasic);
		if (((basic != NULL)) && AS3_NN(FlxBasic *, basic)->exists) {
			V_FlxBasic_kill(basic);
		}
	}
	SUPER(FlxBasic_kill((FlxBasic *)self));
}

/**
 * Helper function for the sort process.
 *
 * @param 	Obj1	The first object being sorted.
 * @param	Obj2	The second object being sorted.
 *
 * @return	An integer value: -1 (Obj1 before Obj2), 0 (same), or 1 (Obj1 after Obj2).
 */
int32_t FlxGroup_sortHandler(FlxGroup *self, FlxBasic *Obj1, FlxBasic *Obj2)
{
	AS3_SELF(self);
	if (any_to_num(dyn_index_in(NULL, any_obj(Obj1), any_str(self->_sortIndex))) < any_to_num(dyn_index_in(NULL, any_obj(Obj2), any_str(self->_sortIndex)))) {
		return self->_sortOrder;
	} else if (any_to_num(dyn_index_in(NULL, any_obj(Obj1), any_str(self->_sortIndex))) > any_to_num(dyn_index_in(NULL, any_obj(Obj2), any_str(self->_sortIndex)))) {
		return AS3_INT((-(Number)self->_sortOrder));
	}
	return 0;
	return 0;
}

void FlxGroup_static_init(void)
{
}
