// versus_vector_iterator_users.cpp -- a user of the array constructor iterator, linked in as context
//
// Compiled without /GL, so the link holds the iterator (0x4bf0) to its ordinary convention. The copy
// the link uses comes from versus_vector_iterator_link.cpp. Never a unit.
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
