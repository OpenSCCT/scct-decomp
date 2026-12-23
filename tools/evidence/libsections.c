/* libsections.c -- check a library map against the static library it names

   A target's pc/library_maps/<target>.tsv lists functions that came ready-made out of a static
   library. Each row whose evidence starts with "identical: MEMBER" claims that the code section
   of its symbol in that member equals the image from the start of the row's first interval on,
   apart from the four-byte fields the linker fills in (the section's relocations). This program
   checks every such claim and that all intervals of the row lie inside that section, in order.
   It cannot check a row with other evidence. It prints those rows, and their number must be the
   one given as OTHERS (0 when it is left out), so that no row passes unseen.

   cc -std=c99 -O2 -Wall -Wextra -o libsections libsections.c
   libsections LIBRARY.lib IMAGE MAP.tsv [OTHERS]                                               */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char Byte;

typedef struct {
    Byte *Data;
    size_t Size;
} File;

static File load(const char *Path)
{
    File F = { 0, 0 };
    FILE *In = fopen(Path, "rb");
    long Size;

    if (!In || fseek(In, 0, SEEK_END) || (Size = ftell(In)) < 0 || fseek(In, 0, SEEK_SET)) {
        fprintf(stderr, "cannot read %s\n", Path);
        exit(2);
    }
    F.Size = (size_t)Size;
    F.Data = calloc(F.Size + 1, 1);
    if (!F.Data || fread(F.Data, 1, F.Size, In) != F.Size) {
        fprintf(stderr, "cannot read %s\n", Path);
        exit(2);
    }
    fclose(In);
    return F;
}

static unsigned long u32(const Byte *P)
{
    return P[0] | (unsigned long)P[1] << 8 | (unsigned long)P[2] << 16 | (unsigned long)P[3] << 24;
}

static unsigned u16(const Byte *P)
{
    return P[0] | (unsigned)P[1] << 8;
}

/* Whether the object's section of Symbol equals the image at Offset; its size, or 0. */
static size_t section_at(const Byte *Obj, size_t Size, const char *Symbol, const File *Image, size_t Offset)
{
    size_t Table, Count, Strings, I;

    if (Size < 20 || u16(Obj) != 0x14c)
        return 0;
    Table = u32(Obj + 8);
    Count = u32(Obj + 12);
    Strings = Table + 18 * Count;
    if (Table > Size || Count > (Size - Table) / 18)
        return 0;
    for (I = 0; I < Count; I += 1 + Obj[Table + 18 * I + 17]) {
        const Byte *S = Obj + Table + 18 * I, *H;
        char Short[9] = { 0 };
        const char *Name = Short;
        size_t Header, Raw, Length, Relocations, R, B, At;
        Byte *Free;
        int Same = 1;

        memcpy(Short, S, 8);
        if (!u32(S)) {
            At = Strings + u32(S + 4);
            if (At >= Size)
                return 0;
            Name = (const char *)Obj + At;
        }
        if (strcmp(Name, Symbol) || u32(S + 8) || !u16(S + 12) || u16(S + 12) > u16(Obj + 2))
            continue;
        Header = 20 + (size_t)u16(Obj + 16) + 40 * ((size_t)u16(S + 12) - 1);
        if (Header + 40 > Size)
            continue;
        H = Obj + Header;
        Length = u32(H + 16);
        Raw = u32(H + 20);
        Relocations = u32(H + 24);
        if (!(u32(H + 36) & 0x20) || !Length || Raw > Size || Length > Size - Raw
            || Offset > Image->Size || Length > Image->Size - Offset
            || Relocations > Size || 10 * (size_t)u16(H + 32) > Size - Relocations)
            continue;
        Free = calloc(Length + 4, 1);
        if (!Free)
            exit(2);
        for (R = 0; R < u16(H + 32); R++)
            if (u32(Obj + Relocations + 10 * R) < Length)
                memset(Free + u32(Obj + Relocations + 10 * R), 1, 4);
        for (B = 0; Same && B < Length; B++)
            Same = Free[B] || Obj[Raw + B] == Image->Data[Offset + B];
        free(Free);
        if (Same)
            return Length;
    }
    return 0;
}

/* The section size when a member called Member holds Symbol with the image's bytes, else 0. */
static size_t library_at(const File *Lib, const char *Member, const char *Symbol, const File *Image, size_t Offset)
{
    size_t P = 8;
    const char *Long = "";
    size_t LongSize = 0;

    while (P + 60 <= Lib->Size) {
        const char *H = (const char *)Lib->Data + P;
        char Field[17] = { 0 }, Digits[11] = { 0 };
        const char *Name = Field;
        size_t Size, Length;

        memcpy(Field, H, 16);
        memcpy(Digits, H + 48, 10);
        Size = strtoul(Digits, 0, 10);
        P += 60;
        if (Size > Lib->Size - P)
            break;
        if (!strncmp(Field, "//", 2))
            Long = (const char *)Lib->Data + P, LongSize = Size;
        else {
            if (Field[0] == '/' && Field[1] >= '0' && Field[1] <= '9') {
                size_t At = strtoul(Field + 1, 0, 10);
                Name = At < LongSize ? Long + At : "";
            }
            Length = strlen(Member);
            if (!strncmp(Name, Member, Length) && (!Name[Length] || Name[Length] == '/' || Name[Length] == ' ')) {
                size_t Found = section_at(Lib->Data + P, Size, Symbol, Image, Offset);
                if (Found)
                    return Found;
            }
        }
        P += Size + (Size & 1);
    }
    return 0;
}

/* Whether Text is a list of ascending start-end intervals; the last end goes to Stop. */
static int intervals(const char *Text, size_t *Stop)
{
    size_t Last = 0;

    for (;;) {
        char *End;
        size_t Low = strtoul(Text, &End, 16), High;

        if (End == Text || *End != '-' || Low < Last)
            return 0;
        Text = End + 1;
        High = strtoul(Text, &End, 16);
        if (End == Text || High <= Low)
            return 0;
        Last = High;
        if (!*End) {
            *Stop = Last;
            return 1;
        }
        if (*End != ',')
            return 0;
        Text = End + 1;
    }
}

int main(int Argc, char **Argv)
{
    static const char Claim[] = "identical: ";
    File Lib, Image, Map;
    char *Line;
    int Checked = 0, Bad = 0, Other = 0, Others;

    if (Argc != 4 && Argc != 5) {
        fprintf(stderr, "usage: libsections LIBRARY.lib IMAGE MAP.tsv [OTHERS]\n");
        return 2;
    }
    Others = Argc == 5 ? atoi(Argv[4]) : 0;
    Lib = load(Argv[1]);
    Image = load(Argv[2]);
    Map = load(Argv[3]);
    if (Lib.Size < 8 || memcmp(Lib.Data, "!<arch>\n", 8)) {
        fprintf(stderr, "%s is not a COFF archive\n", Argv[1]);
        return 2;
    }
    for (Line = strtok((char *)Map.Data, "\r\n"); Line; Line = strtok(0, "\r\n")) {
        char *Name, *Evidence, *End;
        size_t Start, Stop, Length;

        if (Line[0] == '#')
            continue;
        Name = strchr(Line, '\t');
        Evidence = Name ? strchr(Name + 1, '\t') : 0;
        if (!Evidence) {
            printf("BAD  %s: three fields expected\n", Line);
            Bad++;
            continue;
        }
        *Name++ = 0;
        *Evidence++ = 0;
        if (!intervals(Line, &Stop)) {
            printf("BAD  %s %s: intervals must be ascending start-end pairs\n", Line, Name);
            Bad++;
            continue;
        }
        if (strncmp(Evidence, Claim, sizeof Claim - 1)) {
            printf("OTHER %s %s: %s\n", Line, Name, Evidence);
            Other++;
            continue;
        }
        Evidence += sizeof Claim - 1;
        End = strpbrk(Evidence, " ;,");
        if (End)
            *End = 0;
        Start = strtoul(Line, 0, 16);
        Length = library_at(&Lib, Evidence, Name, &Image, Start);
        if (!Length || Stop > Start + Length) {
            printf("BAD  %s %s: %s in %s\n", Line, Name, Length ? "longer than its section" : "no identical section",
                   Evidence);
            Bad++;
        }
        Checked++;
    }
    printf("%d rows checked against the library, %d bad, %d with other evidence\n", Checked, Bad, Other);
    if (Other != Others)
        printf("%d rows with other evidence expected\n", Others);
    return Bad != 0 || Other != Others;
}
