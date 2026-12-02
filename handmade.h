#if !defined(HANDMADE_H)
#include <math.h>
#include <stdint.h>
#include <float.h>
#include "handmade_config.h"

#define local_persist static
#define global_variable static
#define internal static
#define Pi32 3.14159265359f
#define Tau32 6.28318530718f
#define Minimum(A, B) ((A < B) ? A : B)
#define Maximum(A, B) ((A > B) ? A : B)


#if !defined(COMPILER_MSVC)
#define COMPILER_MSVC 0
#endif

#if !defined(COMPILER_LLVM)
#define COMPILER_LLVM 0
#endif

#if !COMPILER_MSVC && !COMPILER_LLVM
#if _MSC_VER
#undef COMPILER_MSVC
#define COMPILER_MSVC 1
#else
#undef COMPILER_LLVM
#define COMPILER_LLVM 1
#endif
#endif

#if COMPILER_MSVC
#include <intrin.h>
#pragma intrinsic(_BitScanForward)
#endif

typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;

typedef int8_t int8;
typedef int16_t int16;
typedef int32_t int32;
typedef int64_t int64;
typedef size_t memory_index;

typedef int32 bool32;

typedef float real32;
typedef double real64;

#define Real32Maximum FLT_MAX
#include "handmade_intrisic.h"
#include "handmade_math.h"
#include "handmade_world.h"
#include "handmade_sim_region.h"
#include "handmade_entity.h"
#include "handmade_render_group.h"
#include "handmade_file_formats.h"


struct memory_arena
{
  memory_index Size;
  uint8 *Base;
  memory_index Used;

  int32 TempCount;
};

struct temporary_memory
{
  memory_index Used;
  memory_arena *Arena;
};

struct task_with_memory
{
  bool32 BeingUsed;
  memory_arena Arena;

  temporary_memory MemoryFlush;
};

typedef struct platform_file_handle
{
  bool32 NoErrors;
  void *Platform;
} platform_file_handle;

typedef struct platform_file_group
{
  uint32 FileCount;
  void *Platform;
} platform_file_group;

struct debug_read_file_result
{
  uint32 ContentSize;
  void* Contents;
};

typedef enum platform_file_type
{
  PlatformFileType_AssetFile,
  PlatformFileType_SavedFile,
} platform_file_type;

typedef struct debug_process_state
{
  bool32 StartedSuccessfully;
  bool32 IsRunning;
  int32 ReturnCode;
} debug_process_state;

typedef struct debug_executing_process
{
  uint64 Handle;
} debug_executing_process;


#define PLATFORM_GET_ALL_FILE_OF_TYPE_BEGIN(name) platform_file_group name(platform_file_type Type, void *PlatformState)
typedef PLATFORM_GET_ALL_FILE_OF_TYPE_BEGIN(platform_get_all_file_of_type_begin);

#define PLATFORM_GET_ALL_FILE_OF_TYPE_END(name) void name(platform_file_group *FileGroup)
typedef PLATFORM_GET_ALL_FILE_OF_TYPE_END(platform_get_all_file_of_type_end);

#define PLATFORM_OPEN_FILE(name) platform_file_handle name(platform_file_group *FileGroup, void *PlatformState)
typedef PLATFORM_OPEN_FILE(platform_open_next_file);

#define PLATFORM_READ_DATA_FROM_FILE(name) void name(platform_file_handle *Source, uint64 Offset, uint64 Size, void *Dest)
typedef PLATFORM_READ_DATA_FROM_FILE(platform_read_data_from_file);

#define PLATFORM_FILE_ERROR(name) void name(platform_file_handle *Handle, char *Message)
typedef PLATFORM_FILE_ERROR(platform_file_error);

#define PLATFORM_ALLOCATE_MEMORY(name) void *name(memory_index Size)
typedef PLATFORM_ALLOCATE_MEMORY(platform_allocate_memory);

#define PLATFORM_DEALLOCATE_MEMORY(name) void name(void *Memory)
typedef PLATFORM_DEALLOCATE_MEMORY(platform_deallocate_memory);


#define PlatformNoFileErrors(Handle) ((Handle)->NoErrors)

struct platform_work_queue;
#define PLATFORM_WORK_QUEUE_CALLBACK(name) void name(platform_work_queue *Queue, void *Data)
typedef PLATFORM_WORK_QUEUE_CALLBACK(platform_work_queue_callback);

typedef void platform_add_entry(platform_work_queue *Queue, platform_work_queue_callback *Callback, void *Data);
typedef void platform_complete_all_work(platform_work_queue *Queue);

#define DEBUG_PLATFORM_FREE_FILE_MEMORY(name) void name (void *Memory)
typedef DEBUG_PLATFORM_FREE_FILE_MEMORY(debug_platform_free_file_memory);

#define DEBUG_PLATFORM_READ_ENTIRE_FILE(name) debug_read_file_result name (char *Filename)
typedef DEBUG_PLATFORM_READ_ENTIRE_FILE(debug_platform_read_entire_file);

#define DEBUG_PLATFORM_WRITE_ENTIRE_FILE(name) bool32 name (char *Filename, uint32 MemorySize, void *Memory)
typedef DEBUG_PLATFORM_WRITE_ENTIRE_FILE(debug_platform_write_entire_file);

#define DEBUG_PLATFORM_EXECUTE_SYS_COMMAND(name) debug_executing_process name (char *Path, char *Command, char *CommandLine)
typedef DEBUG_PLATFORM_EXECUTE_SYS_COMMAND(debug_platform_execute_sys_command);

#define DEBUG_PLATFORM_GET_PROCESS_STATE(name) debug_process_state name (debug_executing_process Process)
typedef DEBUG_PLATFORM_GET_PROCESS_STATE(debug_platform_get_process_state);


struct platform_api
{
  void *PlatformState;

  platform_add_entry *AddEntry;
  platform_complete_all_work *CompleteAllWork;

  platform_get_all_file_of_type_begin *GetAllFilesOfTypeBegin;
  platform_get_all_file_of_type_end *GetAllFilesOfTypeEnd;
  platform_open_next_file *OpenNextFile;
  platform_read_data_from_file *ReadDataFromFile;
  platform_file_error *FileError;

  platform_allocate_memory *AllocateMemory;
  platform_deallocate_memory *DeallocateMemory;
 
  debug_platform_free_file_memory *DEBUGFreeFileMemory;
  debug_platform_read_entire_file *DEBUGReadEntireFile;
  debug_platform_write_entire_file *DEBUGWriteEntireFile;
  debug_platform_execute_sys_command *DEBUGExecuteSysCommand;
  debug_platform_get_process_state *DEBUGGetProcessState;
};

global_variable platform_api Platform;

#include "handmade_asset.h"
#include "handmade_audio.h"

#define ArrayCount(Array) (sizeof(Array)/sizeof(Array[0]))

#if HANDMADE_SLOW
#define Assert(Expr) if(!(Expr)) {*(int *)0=0;}
#else
#define Assert(Expr)
#endif
#define InvalidCodePath Assert(!"InvalidCodePath")
#define InvalidDefaultCase default: {InvalidCodePath;} break
#define AlingPow2(Value, Alignment) ((Value + (Alignment - 1)) & ~(Aligment - 1))
#define Align4(value) ((value + 3) & ~3)
#define Align8(value) ((value + 7) & ~7)
#define Align16(value) ((value + 15) & ~15)

#if H_INTERNAL
#if _MSC_VER
#if 0
#define BEGIN_TIMED_BLOCK_(StartCycleCount) StartCycleCount = __rdtsc();
#define BEGIN_TIMED_BLOCK(ID) uint64 StartCycleCount##ID; BEGIN_TIMED_BLOCK_(StartCycleCount##ID)
#define END_TIMED_BLOCK_(StartCycleCount, ID) DebugGlobalMemory->Counter[DebugCycleCounter_##ID].CycleCount += __rdtsc() - StartCycleCount;  ++DebugGlobalMemory->Counter[DebugCycleCounter_##ID].HitCount;
#define END_TIMED_BLOCK_(StartCycleCount, ID) DebugGlobalMemory->Counter[ID].CycleCount += __rdtsc() - StartCycleCount; ++DebugGlobalMemory->Counter[ID].HitCount;
#define END_TIMED_BLOCK(ID) END_TIMED_BLOCK_(StartCycleCount##ID, DebugCycleCounter_##ID)
#else
#define BEGIN_TIMED_BLOCK(ID)
#define END_TIMED_BLOCK(ID)
#endif
#endif
#endif



#define Kilobytes(value) ((value)*1024LL)
#define Megabytes(value) (Kilobytes(value)*1024LL)
#define Gigabytes(value) (Megabytes(value)*1024LL)
#define Terabytes(value) (Gigabytes(value)*1024LL)

inline uint32 SafeTruncateUInt64(uint64 Value)
{
  Assert(Value <= 0xFFFFFFFF);
  uint32 Result = (uint32)Value;
  return Result;
}

inline uint16 SafeTruncateUInt16(int32 Value)
{
  Assert(Value <= 65535);
  Assert(Value >= 0);
  uint16 Result = (uint16)Value;
  return Result;
}

inline uint16 SafeTruncateInt16(int32 Value)
{
  Assert(Value < 32767);
  Assert(Value >= -32768);
  uint16 Result = (int16)Value;
  return Result;
}

//Services that game provide for the platform layer
struct game_offscreen_buffer
{
  void *Memory;
  int Width;
  int Height;
  int Pitch;
  int BytesPerPixel;
};

struct game_sound_output_buffer
{
  int SamplesPerSecond;
  int SampleCount;
  int16 *Samples;
};

struct game_button_state
{
  int HalfTransitionCount;
  bool32 EndedDown;
};

struct game_controller_input
{
  bool32 IsAnalog;
  bool32 IsConnected;
  
  real32 AvarageStickX;
  real32 AvarageStickY;

  union
  {
    game_button_state Buttons[12];
    struct
    {
      game_button_state MoveUp;
      game_button_state MoveDown;
      game_button_state MoveLeft;
      game_button_state MoveRight;

      game_button_state ActionUp;
      game_button_state ActionDown;
      game_button_state ActionLeft;
      game_button_state ActionRight;
      
      game_button_state LeftShoulder;
      game_button_state RigthShoulder;

      game_button_state Start;
      game_button_state Back;

      //Just for checking that the size of struct match with Buttons array
      game_button_state Terminator;
    };
  };
};

enum game_input_mouse_button
{
  PlatformMouseButton_Left,
  PlatformMouseButton_Middle,
  PlatformMouseButton_Rigth,
  PlatformMouseButton_Extended0,
  PlatformMouseButton_Extended1,

  PlatformMouseButton_Count,
};

struct game_input
{
  game_button_state MouseButtons[PlatformMouseButton_Count];
  real32 MouseX, MouseY, MouseZ;
  
  real32 dtForFrame;
  
  game_controller_input Controllers[5];
};

inline bool32 WasPressed(game_button_state State)
{
  bool32 Result = ((State.HalfTransitionCount > 1) || (State.HalfTransitionCount == 1) && (State.EndedDown));
  return Result;
}

inline game_controller_input *GetController(game_input *Input, int ControllerIndex)
{
  Assert(ControllerIndex < ArrayCount(Input->Controllers));
  game_controller_input *Result = &Input->Controllers[ControllerIndex];
  return Result;
}

#define BITMAP_BYTES_PER_PIXEL 4
/*struct loaded_bitmap
{
  int32 Width;
  int32 Height;
  void *Memory;
  int32 Pitch;
};*/

#define HIT_POINT_SUB_COUNT 4

struct low_entity
{
  sim_entity Sim;
  world_position P;
};

struct controlled_hero
{
  uint32 EntityIndex;
  v2 ddPlayer;
  v2 dSword;
  real32 dvZ;
};

struct pairwise_collision_rule
{
  bool32 CanCollide;
  uint32 StorageIndexA;
  uint32 StorageIndexB;

  pairwise_collision_rule *NextInHash;
};

struct ground_buffer
{
  world_position P;
  loaded_bitmap Bitmap;
};

struct particle
{
  v3 P;
  v3 dP;
  v3 ddP;
  v4 Color;
  v4 dColor;

  bitmap_id BitmapID;
};

#include "handmade_random.h"

struct particle_cel
{
  real32 Density;
  v3 VelocityTimesDensity;
};

struct game_state
{
  bool32 IsInitialized;
  
  memory_arena WorldArena;
  world* World;
  world_position CameraP;

  real32 TypicalFloorHeight;

  uint32 PlayerCount;
  controlled_hero ControlledHeroes[ArrayCount(((game_input *)0)->Controllers)];

  uint32 LowEntityCount;
  low_entity LowEntities[100000];
  
  uint32 CameraFollowEntityIndex;
  
  pairwise_collision_rule *CollisionRuleHash[256];
  pairwise_collision_rule *FirstFreeCollisionRule;

  sim_entity_collision_volume_group *NullCollision;
  sim_entity_collision_volume_group *SwordCollision;
  sim_entity_collision_volume_group *PlayerCollision;
  sim_entity_collision_volume_group *StairCollision;
  sim_entity_collision_volume_group *MonsterCollision;
  sim_entity_collision_volume_group *WallCollision;
  sim_entity_collision_volume_group *FamiliarCollision;
  sim_entity_collision_volume_group *StandardRoomCollision;

  loaded_bitmap TestDiffuse;
  loaded_bitmap TestNormal;
  
  loaded_sound TestSound;
  uint32 TestSampleIndex;
  bool32 PlayAudio;

  audio_state AudioState;
  playing_sound *PlayingAudio;

  particle Particles[64];
  uint32 NextParticle;

#define PARTICLE_CEL_DIM 16
  particle_cel ParticleCels[PARTICLE_CEL_DIM][PARTICLE_CEL_DIM];
  
  random_series Effects;
  
  real32 Time;
};

struct transient_state
{
  bool32 Initialized;
  memory_arena TranArena;

  task_with_memory Tasks[4];
  
  uint32 GroundBufferCount;
  loaded_bitmap GroundBitmapTemplate;
  ground_buffer *GroundBuffers;
  
  platform_work_queue *HighPriorityQueue;
  platform_work_queue *LowPriorityQueue;

  uint32 EnvMapWidth;
  uint32 EnvMapHeight;
  environment_map EnvMaps[3];

  game_assets *Assets;
};

struct game_memory
{
  uint64 PermanentStorageSize;
  void *PermanentStorage;

  uint64 TransientStorageSize;
  void *TransientStorage;

  uint64 DebugStorageSize;
  void *DebugStorage;

  platform_work_queue *HighPriorityQueue;
  platform_work_queue *LowPriorityQueue;

  bool32 ExcutableReloaded;


  platform_api PlatformAPI;

};

struct debug_table;
#define DEBUG_FRAME_END(name) debug_table *name(game_memory *Memory)
typedef DEBUG_FRAME_END(debug_frame_end);


internal void InitializeArena(memory_arena *Arena, memory_index Size, void* Base)
{
  Arena->Size = Size;
  Arena->Base = (uint8 *)Base;
  Arena->Used = 0;
  Arena->TempCount = 0;
}

inline memory_index GetAlignmentOffset(memory_arena *Arena, memory_index Alignment)
{
  memory_index ResultPointer = (memory_index)Arena->Base + Arena->Used;
  memory_index AlignmentOffset = 0;

  memory_index AlignmentMask = Alignment - 1;
  if(ResultPointer & AlignmentMask)
  {
    AlignmentOffset = Alignment - (ResultPointer & AlignmentMask); 
  }

  return AlignmentOffset;
}

inline memory_index GetArenaSizeRemaing(memory_arena *Arena, memory_index Alignment = 4)
{
  memory_index Result = Arena->Size - (Arena->Used + GetAlignmentOffset(Arena, Alignment));
  return Result;
}

#define PushStruct(Arena, type, ...) (type *)PushSize(Arena, sizeof(type), ## __VA_ARGS__)
#define PushArray(Arena, Count, type, ...) (type *)PushSize(Arena, Count * sizeof(type), ## __VA_ARGS__)
internal void *PushSize(memory_arena *Arena, memory_index Size, memory_index Alignment = 4)
{
  memory_index AlignmentOffset = GetAlignmentOffset(Arena, Alignment);
  Size += AlignmentOffset;
  Assert((Arena->Used + Size) <= Arena->Size);
  void *Result = Arena->Base + Arena->Used + AlignmentOffset;
  Arena->Used += Size;

  return Result;
}

#define ZeroStruct(Instance) ZeroSize(sizeof(Instance), &Instance)
#define ZeroArray(Counter, Pointer) ZeroSize(Count*sizeof(Pointer[o]), Pointer)
inline void ZeroSize(memory_index Size, void *Ptr)
{
  uint8 *Byte = (uint8 *)Ptr;
  while(Size--)
  {
    *Byte++= 0;
  }
}

inline void Copy(memory_index Size, void *SourceInit, void *DestInit)
{
  uint8 *Source = (uint8*)SourceInit;
  uint8 *Dest = (uint8*)DestInit;
  while(Size--)
  {
    *Dest++ = *Source++;
  }
}

inline temporary_memory BeginTemporaryMemory(memory_arena *Arena)
{
  temporary_memory Result;

  Result.Arena = Arena;
  Result.Used = Arena->Used;

  ++Arena->TempCount;
  
  return Result;
}

inline void EndTemporaryMemory(temporary_memory TempMem)
{
  memory_arena *Arena = TempMem.Arena;
  Assert(Arena->Used >= TempMem.Used);
  Arena->Used = TempMem.Used;
  Assert(Arena->TempCount > 0);
  --Arena->TempCount;
}


inline void CheckArena(memory_arena *Arena)
{
  Assert(Arena->TempCount == 0);
}

inline void SubArena(memory_arena *Result, memory_arena *Arena, memory_index Size, memory_index Alignment = 16)
{
  Result->Size = Size;
  Result->Base = (uint8 *)PushSize(Arena, Size, Alignment);
  Result->Used = 0;
  Result->TempCount = 0;
}

#define GAME_UPDATE_AND_RENDER(name) void name(game_memory *Memory, game_input *Input, game_offscreen_buffer* Buffer)
typedef GAME_UPDATE_AND_RENDER(game_update_and_render);


#define GAME_GET_SOUND_SAMPLES(name) void name(game_memory *Memory, game_sound_output_buffer *SoundBuffer)
typedef GAME_GET_SOUND_SAMPLES(game_get_sound_samples);

inline low_entity *GetLowEntity(game_state *GameState, uint32 LowIndex)
{
  low_entity *Result = 0;
  if((LowIndex > 0) && (LowIndex < GameState->LowEntityCount))
  {
    Result = GameState->LowEntities + LowIndex;
  }
  return Result;
}

internal void AddCollisionRule(game_state *GameState, uint32 StorageIndexA, uint32 StorageIndexB, bool32 ShouldCollide);

internal void ClearCollisionRulesFor(game_state *GameState, uint32 StorageIndex);

#if COMPILER_MSVC

struct debug_record
{
  char *Filename;
  char *BlockName;
  uint32 LineNumber;
  uint32 Reserved;
  uint64 HitCount_CycleCount;
};

enum debug_event_type
{
  DebugEvent_FrameMarker,
  DebugEvent_BeginBlock,
  DebugEvent_EndBlock,
};

struct theardid_coreindex
{
  uint16 TheardIndex;
  uint16 CoreIndex;
};

struct debug_event
{
  uint64 Clock;
  union
  {
    theardid_coreindex TC;
    real32 SecondsElapsed;
  };
  uint16 DebugRecordIndex;
  uint8 TranslationUnit;
  uint8 Type;
};

#define MAX_DEBUG_EVENT_ARRAY_COUNT 8
#define MAX_DEBUG_EVENT_COUNT (16*65536)
#define MAX_DEBUG_RECORD_COUNT 65536
#define MAX_TRANSLATION_UNITS 3
struct debug_table
{
  uint32 CurrentEventArrayIndex;
  uint64 volatile EventArrayIndex_EventIndex;
  uint32 RecordCount[MAX_TRANSLATION_UNITS];
  uint32 EventCount[MAX_DEBUG_EVENT_ARRAY_COUNT];
  debug_event Events[MAX_DEBUG_EVENT_ARRAY_COUNT][MAX_DEBUG_EVENT_COUNT];
  debug_record Records[MAX_TRANSLATION_UNITS][MAX_DEBUG_EVENT_COUNT];
};

extern debug_table *GlobalDebugTable;


#define RecordCommonEvent(RecordIndex, EventType)			\
  uint64 ArrayIndex_EventIndex = AtomicAddU64(&GlobalDebugTable->EventArrayIndex_EventIndex, 1); \
  uint32 EventIndex = (ArrayIndex_EventIndex & 0xFFFFFFFF);		\
  Assert(EventIndex < MAX_DEBUG_EVENT_COUNT);				\
  debug_event *Event = GlobalDebugTable->Events[ArrayIndex_EventIndex >> 32] + EventIndex; \
  Event->Clock = __rdtsc();						\
  Event->DebugRecordIndex = (uint16)RecordIndex;			\
  Event->TranslationUnit = TRANSLATION_UNIT_INDEX;			\
  Event->Type = (uint8)EventType;														


//Maybe replace this traslation units array with an hashtable, it's kinda janky
//but it works for now
#define RecordDebugEvent(RecordIndex, EventType) \
{ \
    RecordCommonEvent(RecordIndex, EventType); \
    Event->TC.TheardIndex = (uint16)GetTheardID(); \
    Event->TC.CoreIndex = 0; \
}									


#define FRAME_MARKER(ElapsedSeconds)					\
{									\
  int Counter = __COUNTER__;						\
  RecordCommonEvent(Counter, DebugEvent_FrameMarker);			\
  Event->SecondsElapsed = ElapsedSeconds;				\
  debug_record *Record = GlobalDebugTable->Records[TRANSLATION_UNIT_INDEX] + Counter; \
  Record->BlockName = "Frame Marker";					\
  Record->Filename = __FILE__;						\
  Record->LineNumber = __LINE__;					\
}									


#if HANDMADE_PROFILE



#define TIMED_BLOCK__(BlockName, Number, ...) timed_block TimedBlock##Number(__COUNTER__, __FILE__, __LINE__, BlockName, ##__VA_ARGS__)
#define TIMED_BLOCK_(BlockName, Number, ...) TIMED_BLOCK__(BlockName, Number, ##__VA_ARGS__)
#define TIMED_BLOCK(BlockName, ...) TIMED_BLOCK_(#BlockName, __LINE__, ##__VA_ARGS__)

#define TIMED_FUNCTION(...) TIMED_BLOCK_(__FUNCTION__, __LINE__, ##__VA_ARGS__)



#define BEGIN_BLOCK_(Counter, FilenameInit, LineNumberInit, BlockNameInit) \
{\
  debug_record *Record = GlobalDebugTable->Records[TRANSLATION_UNIT_INDEX] + Counter; \
  Record->Filename = FilenameInit;					\
  Record->LineNumber = LineNumberInit;					\
  Record->BlockName = BlockNameInit;					\
  RecordDebugEvent(Counter, DebugEvent_BeginBlock);			\
}

#define END_BLOCK_(Counter) \
     RecordDebugEvent(Counter, DebugEvent_EndBlock);
 
#define BEGIN_BLOCK(Name) \
  int Counter_##Name = __COUNTER__ ; \
  BEGIN_BLOCK_(Counter_##Name, __FILE__, __LINE__, #Name);
 
#define END_BLOCK(Name) END_BLOCK_(Counter_##Name);

struct timed_block
{
  int Counter;
  
  timed_block(int CounterInit, char *Filename, int LineNumber, char *BlockName, int HitCountInit = 1)
  {
    Counter = CounterInit;
    BEGIN_BLOCK_(Counter, Filename, LineNumber, BlockName);
  }
  
  ~timed_block()
  {
    END_BLOCK_(Counter);
  }
  
};
#else

#define TIMED_BLOCK__(BlockName, Number, ...) 
#define TIMED_BLOCK_(BlockName, Number, ...) 
#define TIMED_BLOCK(BlockName, ...) 
#define TIMED_FUNCTION(...) 

#endif

#endif

#include "handmade_debug.h"


#define HANDMADE_H
#endif
