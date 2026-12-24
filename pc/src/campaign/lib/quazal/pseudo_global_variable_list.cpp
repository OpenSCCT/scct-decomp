// pseudo_global_variable_list.cpp -- the list of all pseudo global variables
#include "pseudo_global_variable.h"

namespace Quazal {

// PseudoGlobalVariableList::Add -- puts a variable at the end of the list. The name is invented.
void PseudoGlobalVariableList::Add(PseudoGlobalVariableRoot *variable)
{
    if (s_pFirst == 0) {
        s_pFirst = variable;
        s_count = 1;
        return;
    }
    PseudoGlobalVariableRoot *last = s_pFirst;
    while (last->GetNext() != 0) {
        last = last->GetNext();
    }
    last->SetNext(variable);
    s_count++;
}

// PseudoGlobalVariableList::Remove -- takes a variable out of the list. The name is invented.
void PseudoGlobalVariableList::Remove(PseudoGlobalVariableRoot *variable)
{
    if (s_pFirst == variable) {
        s_pFirst = s_pFirst->GetNext();
        variable->SetNext(0);
        s_count--;
        return;
    }
    PseudoGlobalVariableRoot *previous = 0;
    PseudoGlobalVariableRoot *current = s_pFirst;
    while (current != 0) {
        if (current == variable) {
            previous->SetNext(current->GetNext());
            variable->SetNext(0);
            s_count--;
            return;
        }
        previous = current;
        current = current->GetNext();
    }
}

// PseudoGlobalVariableList::Get -- the variable at a place of the list. The name is invented.
PseudoGlobalVariableRoot *PseudoGlobalVariableList::Get(unsigned int index)
{
    PseudoGlobalVariableRoot *variable = s_pFirst;
    for (unsigned int i = 0; i < index; i++) {
        variable = variable->GetNext();
    }
    return variable;
}

// PseudoGlobalVariableList::Find -- the place of a variable in the list. The name is invented.
unsigned int PseudoGlobalVariableList::Find(PseudoGlobalVariableRoot *variable)
{
    PseudoGlobalVariableRoot *current = s_pFirst;
    unsigned int index = 0;
    while (current != 0) {
        if (current == variable) {
            return index;
        }
        current = current->GetNext();
        index++;
    }
    return 0xffff;
}

// PseudoGlobalVariableList::AllocateContexts -- makes room in every variable. The name is invented.
void PseudoGlobalVariableList::AllocateContexts()
{
    PseudoGlobalVariableRoot *variable = s_pFirst;
    while (variable != 0) {
        variable->AllocateContexts();
        variable = variable->GetNext();
    }
}

// PseudoGlobalVariableList::FreeContexts -- gives the room in every variable back. The name is invented.
void PseudoGlobalVariableList::FreeContexts()
{
    PseudoGlobalVariableRoot *variable = s_pFirst;
    while (variable != 0) {
        variable->FreeContexts();
        variable = variable->GetNext();
    }
}

// PseudoGlobalVariableList::ResetContext -- gives every variable its first value. The name is invented.
void PseudoGlobalVariableList::ResetContext(unsigned int context)
{
    PseudoGlobalVariableRoot *variable = s_pFirst;
    while (variable != 0) {
        variable->ResetContext(context);
        variable = variable->GetNext();
    }
}

// PseudoGlobalVariableList::GetCount -- the number of variables. The name is invented.
unsigned int PseudoGlobalVariableList::GetCount()
{
    return s_count;
}

} // namespace Quazal
