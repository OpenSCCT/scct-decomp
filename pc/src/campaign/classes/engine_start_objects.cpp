// engine_start_objects.cpp -- global objects of the engine and of the game whose start-up code only calls a constructor
//
// Every object has a data section of its own, which the byte gate needs to tell them apart. Only the constructors and
// destructors show in the program, so the names of the classes and objects are invented unless a comment says otherwise.
#include "../core/containers.h"
#include "../core/malloc_windows.h"
#include "../math/core_math.h"

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *Section);

// VIEW: an object that a constructor and a destructor without arguments handle
template<int NUMBER> class MadeObject {
public:
    MadeObject();
    ~MadeObject();

private:
    INT unk_0;
};

// VIEW: an object whose constructor takes one number
template<int NUMBER> class SizedObject {
public:
    SizedObject(INT Size);
    ~SizedObject();

private:
    INT unk_0;
};

// VIEW: an object that nothing cleans up
template<int NUMBER> class LastingObject {
public:
    LastingObject();

private:
    INT unk_0;
};

// VIEW: the constants of a canvas pass, to be joined with the materials headers. 0x1c4940 fills them in.
class PassConstants {
public:
    PassConstants();                // 0x1c4940

private:
    INT unk_0[19];
};

// VIEW: a grid of cells, made by 0x21f370
class CellGrid {
public:
    CellGrid(INT Columns, INT Rows, INT unk_1c, INT unk_20, INT unk_4, INT unk_8);

private:
    INT unk_0[13];
};

// Three equal numbers, for example a grey.
struct EqualVector {
    EqualVector(FLOAT Value) : X(Value), Y(Value), Z(Value) {}

    FLOAT X, Y, Z;
};

// The function at 0x43330 makes a plane from three points. The program uses it here with three equal points.
class PlaneOfPoints {
public:
    PlaneOfPoints(EqualVector A, EqualVector B, EqualVector C);     // 0x43330

private:
    FLOAT X, Y, Z, W;
};

// A lock that the start-up code initializes itself.
class EngineLock {
public:
    EngineLock() { InitializeCriticalSection(&Section); }
    ~EngineLock();                  // the exit function deletes the section

private:
    CRITICAL_SECTION Section;
};

// An element of 0x94 bytes without a destructor.
struct LargeRecord {
    INT unk_0[37];
};

// An element of 0x18 bytes whose text has a destructor.
struct TextRecord {
    ~TextRecord();

    INT unk_0[6];
};

// The text with the version of the game: "1.05.157".
extern const TCHAR *GVersionText;   // 0x111c22b8

#pragma bss_seg(".bss$01")
static MadeObject<1> s_object1;                 // 0x111f3320
#pragma bss_seg(".bss$02")
static LastingObject<1> s_object2;              // 0x111f5630
#pragma bss_seg(".bss$03")
static SizedObject<1> s_object3(0);             // 0x111f5f14
#pragma bss_seg(".bss$04")
static SizedObject<2> s_object4(0);             // 0x111f5f18
#pragma bss_seg(".bss$05")
static MadeObject<2> s_materialPass;            // 0x111f5fac: FMaterialPass, as the exit function shows
#pragma bss_seg(".bss$06")
static PassConstants s_passConstants1;          // 0x111f8a90
#pragma bss_seg(".bss$07")
static MadeObject<3> s_mapList;                 // 0x111fa2e0: GMapList
#pragma bss_seg(".bss$08")
static PassConstants s_passConstants2;          // 0x111fa6e8
#pragma bss_seg(".bss$09")
static PassConstants s_passConstants3;          // GCanvasPassConstants
#pragma bss_seg(".bss$10")
static MadeObject<4> s_object5;                 // 0x1120a8a0
#pragma bss_seg(".bss$11")
static MadeObject<5> s_object6;                 // 0x1120a91c
#pragma bss_seg(".bss$12")
static PassConstants s_passConstants4;          // 0x1120a950
#pragma bss_seg(".bss$13")
static SizedObject<3> s_object7(0x8000);        // 0x1120a99c
#pragma bss_seg(".bss$14")
static PlaneOfPoints s_plane(0.4f, 0.4f, 0.4f);  // 0x11223818
#pragma bss_seg(".bss$15")
static EngineLock s_lock;                       // 0x112238a4
#pragma bss_seg(".bss$16")
static const TCHAR *s_versionText = GVersionText;       // 0x112238bc
#pragma bss_seg(".bss$17")
static CellGrid s_grid(1, 1, 0, 0, 0, 0);       // 0x11228aa8
#pragma bss_seg(".bss$18")
static LastingObject<2> s_noise;                // 0x11228ad8
#pragma bss_seg(".bss$19")
static LastingObject<3> s_stateTypes;           // GD3DStateTypes
#pragma bss_seg(".bss$20")
static LastingObject<4> s_math;                 // GMath
#pragma bss_seg(".bss$21")
static TArray<TextRecord> s_texts1;             // 0x111f9118, a static of the function at 0xf36f0
#pragma bss_seg(".bss$22")
static TArray<TextRecord> s_texts2;
#pragma bss_seg(".bss$23")
static TArray<LargeRecord> s_records1;          // 0x1122eef0, a static of the function at 0x2e35b0
#pragma bss_seg(".bss$24")
static TArray<LargeRecord> s_records2;          // 0x1122eefc
#pragma bss_seg()
