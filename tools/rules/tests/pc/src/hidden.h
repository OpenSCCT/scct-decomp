// no-game-data: synthetic
// Spellings behind which a finding could hide, shared by hidden.cpp and hidden_other.cpp.
#pragma once

#define HIDDEN_EXTERN extern
#define HIDDEN_ALIGN( Bytes ) __declspec( align( Bytes ) )
#define HIDDEN_ARGS( List ) List
#define HIDDEN_SQUARE( Side ) ( ( Side ) * ( Side ) )
#define HIDDEN_WIDTH( Box ) ( ( Box )->Width )

// A type with the spelling of a parameter in hidden.cpp.
typedef int HiddenFlags;

struct FHiddenBox {
	int Width;
};

// A macro stands between the keyword and the name.
struct HIDDEN_ALIGN( 16 ) FHiddenPlane {
	int X;
	int pad1;
};

extern struct FHiddenOwner *GHiddenOwner;

// hidden.cpp states the bound this leaves out: R2 reports it, an open question in the README.
extern int GHiddenTable[];

#ifdef __cplusplus
struct FHiddenCpp {
	int pad2;
	int X;
};
#else
struct FHiddenCpp {
	int X;
};
#endif
