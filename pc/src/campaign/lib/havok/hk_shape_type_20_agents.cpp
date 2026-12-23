// hk_shape_type_20_agents.cpp -- functions at file offsets 0x513f20 to 0x516870.

// Free function at VA 0x10e13f20: passes two tables of four function addresses to the method at VA
// 0x10e38960 of its argument, the first with the values 7 and 20, the second with 20 and 7. The
// class, function and member names are invented; the addresses and the values are the binary's.

typedef void (*UnkType_10e13f20_Function)();

class UnkType_10e13f20_Table
{
public:
    UnkType_10e13f20_Function unk_00;
    UnkType_10e13f20_Function unk_04;
    UnkType_10e13f20_Function unk_08;
    UnkType_10e13f20_Function unk_0c;
};

class UnkType_10e13f20_Registry
{
public:
    void Unk_10e38960(UnkType_10e13f20_Table* Table, int From, int To);
};

void Unk_10e12b30();

void Unk_10e12bb0();

void Unk_10e12c40();

void Unk_10e12cd0();

void Unk_10e12d30();

void Unk_10e13410();

void Unk_10e135c0();

void Unk_10e13ef0();

// Unk_10e13f20
void Unk_10e13f20(UnkType_10e13f20_Registry* Registry)
{
    UnkType_10e13f20_Table Table;
    Table.unk_00 = Unk_10e135c0;
    Table.unk_04 = Unk_10e12b30;
    Table.unk_08 = Unk_10e12bb0;
    Table.unk_0c = Unk_10e12c40;
    Registry->Unk_10e38960(&Table, 7, 20);
    Table.unk_00 = Unk_10e13ef0;
    Table.unk_04 = Unk_10e12cd0;
    Table.unk_08 = Unk_10e12d30;
    Table.unk_0c = Unk_10e13410;
    Registry->Unk_10e38960(&Table, 20, 7);
}

// Free function at VA 0x10e15590: passes two tables of four function addresses to the method at VA
// 0x10e38960 of its argument, the first with the values 4 and 20, the second with 20 and 4. The
// class, function and member names are invented; the addresses and the values are the binary's.

typedef void (*UnkType_10e15590_Function)();

class UnkType_10e15590_Table
{
public:
    UnkType_10e15590_Function unk_00;
    UnkType_10e15590_Function unk_04;
    UnkType_10e15590_Function unk_08;
    UnkType_10e15590_Function unk_0c;
};

class UnkType_10e15590_Registry
{
public:
    void Unk_10e38960(UnkType_10e15590_Table* Table, int From, int To);
};

void Unk_10e14170();

void Unk_10e141f0();

void Unk_10e14280();

void Unk_10e14350();

void Unk_10e143b0();

void Unk_10e14860();

void Unk_10e14a10();

void Unk_10e14d50();

// Unk_10e15590
void Unk_10e15590(UnkType_10e15590_Registry* Registry)
{
    UnkType_10e15590_Table Table;
    Table.unk_00 = Unk_10e14a10;
    Table.unk_04 = Unk_10e14170;
    Table.unk_08 = Unk_10e141f0;
    Table.unk_0c = Unk_10e14280;
    Registry->Unk_10e38960(&Table, 4, 20);
    Table.unk_00 = Unk_10e14d50;
    Table.unk_04 = Unk_10e14350;
    Table.unk_08 = Unk_10e143b0;
    Table.unk_0c = Unk_10e14860;
    Registry->Unk_10e38960(&Table, 20, 4);
}

// Free function at VA 0x10e16870: passes two tables of four function addresses to the method at VA
// 0x10e38960 of its argument, the first with the values 1 and 20, the second with 20 and 1. The
// class, function and member names are invented; the addresses and the values are the binary's.

typedef void (*UnkType_10e16870_Function)();

class UnkType_10e16870_Table
{
public:
    UnkType_10e16870_Function unk_00;
    UnkType_10e16870_Function unk_04;
    UnkType_10e16870_Function unk_08;
    UnkType_10e16870_Function unk_0c;
};

class UnkType_10e16870_Registry
{
public:
    void Unk_10e38960(UnkType_10e16870_Table* Table, int From, int To);
};

void Unk_10e15860();

void Unk_10e158e0();

void Unk_10e15970();

void Unk_10e15c00();

void Unk_10e15c60();

void Unk_10e15f50();

void Unk_10e16280();

void Unk_10e16800();

// Unk_10e16870
void Unk_10e16870(UnkType_10e16870_Registry* Registry)
{
    UnkType_10e16870_Table Table;
    Table.unk_00 = Unk_10e15f50;
    Table.unk_04 = Unk_10e15860;
    Table.unk_08 = Unk_10e158e0;
    Table.unk_0c = Unk_10e15970;
    Registry->Unk_10e38960(&Table, 1, 20);
    Table.unk_00 = Unk_10e16800;
    Table.unk_04 = Unk_10e15c00;
    Table.unk_08 = Unk_10e15c60;
    Table.unk_0c = Unk_10e16280;
    Registry->Unk_10e38960(&Table, 20, 1);
}
