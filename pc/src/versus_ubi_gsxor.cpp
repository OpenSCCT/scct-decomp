// versus_ubi_gsxor.cpp -- the scrambling of short texts of the ubi.com online library
#include "versus_ubi_crypto.h"

#include <math.h>
#include <string.h>

// CGSXor::Encrypt: inverts the bytes, writes them along the diagonals of a square and reads
// the square back row by row.
void CGSXor::Encrypt( unsigned char* Data, int Size )
{
    int Side;
    int Cells;
    short* Grid;
    int i;
    int j;
    int Row;
    int Column;
    int Written;

    Invert( Data, Size );
    Side = (int)sqrt( (double)Size );
    if ( Side * Side < Size ) {
        Side++;
    }
    Cells = Side * Side;
    Grid = (short*)UbiAllocate( Cells * sizeof( short ) );
    memset( Grid, 0xff, Cells * sizeof( short ) );
    Row = 0;
    Column = 0;
    for ( i = 0; i < Size; i++ ) {
        if ( Column >= Side ) {
            Column = Row + 2;
            Row = Side - 1;
        } else if ( Row < 0 ) {
            Row = Column;
            Column = 0;
        }
        Grid[Row * Side + Column] = Data[i];
        Row--;
        Column++;
    }
    Written = 0;
    for ( i = 0; i < Side; i++ ) {
        for ( j = 0; j < Side; j++ ) {
            if ( Grid[i * Side + j] != -1 ) {
                Data[Written] = (unsigned char)Grid[i * Side + j];
                Written++;
            }
        }
    }
    UbiRelease( Grid );
}

// CGSXor::Decrypt: undoes Encrypt.
void CGSXor::Decrypt( unsigned char* Data, int Size )
{
    double Root;
    int Side;
    unsigned char* Grid;
    int i;
    int Row;
    int Column;

    Root = sqrt( (double)Size );
    Side = (int)Root;
    if ( Side < Root ) {
        Side++;
    }
    Grid = (unsigned char*)UbiAllocate( Side * Side );
    memset( Grid, 0, Side * Side );
    Row = 0;
    Column = 0;
    for ( i = 0; i < Size; i++ ) {
        if ( Column >= Side ) {
            Column = Row + 2;
            Row = Side - 1;
        } else if ( Row < 0 ) {
            Row = Column;
            Column = 0;
        }
        Grid[Row * Side + Column] = 1;
        Row--;
        Column++;
    }
    Row = 0;
    Column = 0;
    i = 0;
    while ( i < Size ) {
        if ( Column >= Side ) {
            Row++;
            Column = 0;
        }
        if ( Grid[Row * Side + Column] != 0 ) {
            Grid[Row * Side + Column] = Data[i];
            i++;
        }
        Column++;
    }
    Row = 0;
    Column = 0;
    for ( i = 0; i < Size; i++ ) {
        if ( Column >= Side ) {
            Column = Row + 2;
            Row = Side - 1;
        } else if ( Row < 0 ) {
            Row = Column;
            Column = 0;
        }
        Data[i] = Grid[Row * Side + Column];
        Row--;
        Column++;
    }
    Invert( Data, Size );
    UbiRelease( Grid );
}
