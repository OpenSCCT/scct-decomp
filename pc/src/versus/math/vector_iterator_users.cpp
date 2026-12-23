// vector_iterator_users.cpp -- a user of the array constructor iterator, linked in as context
//
// The copy the link uses comes from math/vector_iterator_link.cpp. Never a unit.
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
