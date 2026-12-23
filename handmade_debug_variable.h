#if !defined(HANDMADE_DEBUG_VARIABLE_H)

enum debug_variable_type
{
  DebugVariableType_Boolean,
};

struct debug_variable
{
  debug_variable_type Type;
  char *Name;
  bool32 Value;
};

#define DEBUG_VARIABLE_LISTING(Name) DebugVariableType_Boolean, #Name, Name

debug_variable DebugVariableList[] =
{
  DEBUG_VARIABLE_LISTING(DEBUG_UseDebugCamera),
  DEBUG_VARIABLE_LISTING(DEBUG_SpaceOutline),
  DEBUG_VARIABLE_LISTING(DEBUG_Particels),
  DEBUG_VARIABLE_LISTING(DEBUG_GroundOutline),
  DEBUG_VARIABLE_LISTING(DEBUG_UseRoomBaseCamera),
  DEBUG_VARIABLE_LISTING(DEBUG_ShowProfiler),
};

#define HANDMADE_DEBUG_VARIABLE_H
#endif
