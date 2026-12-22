// versus_vector_iterator_users.cpp -- a user of the array constructor iterator, linked in as context
//
// Compiled without /GL. Retail's copy of the iterator (0x4bf0) stands among the launcher's
// functions, which are not compiled /GL either, so the link cannot put it inline.
struct Element {
    int Value;
    Element();
};

struct Row {
    Element Elements[4];
    Row() {}
};

void UseRows(Row *Rows);

void MakeRows()
{
    Row Rows[4];
    UseRows(Rows);
}
