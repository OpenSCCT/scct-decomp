// Cdecl aliases for existing integer dispatch routines. Names are invented.
extern void Unk_1104fec0(int);
extern void Unk_1104f680(int);
extern void Unk_1104f6a0(int);
extern void Unk_1104f6c0(int);
extern void Unk_1104f710(int);
extern void Unk_1104f6e0(int, int);
extern void Unk_1104f800(int);
extern void Unk_1104f820(int);
extern void Unk_1104f920(int, int, int, int, int);
extern void Unk_1104fc80(int, int, int, int);
extern void Unk_1104fcd0(int, int);
extern void Unk_1104fdc0(int, int, int, int, int);
extern void Alias_11049d60(int);

void __cdecl Alias_11046230(int a) { Unk_1104fec0(a); }
void __cdecl Alias_11048e70(int a) { Unk_1104f680(a); }
__declspec(noinline) void __cdecl Alias_11049d60(int a) { Unk_1104f6a0(a); }
void __cdecl Alias_11049d70(int a) { Unk_1104f6c0(a); }
void __cdecl Alias_11049d80(int a) { Unk_1104f710(a); }
void __cdecl Alias_11049d90(int a, int b) { Unk_1104f6e0(a, b); }
void __cdecl Alias_11049da0(int a) { Unk_1104f800(a); }
void __cdecl Alias_11049db0(int a) { Unk_1104f820(a); }
void __cdecl Alias_1104a090(int a, int b, int c, int d, int e) { Unk_1104f920(a, b, c, d, e); }
void __cdecl Alias_1104a2f0(int a, int b, int c, int d) { Unk_1104fc80(a, b, c, d); }
void __cdecl Alias_1104a370(int a, int b) { Unk_1104fcd0(a, b); }
void __cdecl Alias_1104a670(int a, int b, int c, int d, int e) { Unk_1104fdc0(a, b, c, d, e); }
void __cdecl Alias_11042490(int a) { Alias_11049d60(a); }
