// session_data_set_entries.cpp -- the handlers for the data sets of Session, from SessionDDL.cpp
#include "session_definition.h"

namespace Quazal {

// VIEW: the handlers of session_definition.cpp without their bodies, to be joined with that file
#define SESSION_OPERATIONS(Name)                                                                   \
    class Name : public DataSetOperations {                                                        \
    public:                                                                                        \
        virtual bool IsBuffered();                                                                 \
        virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char);                      \
        virtual void Write(DuplicatedObject *, DataSet *dataSet, unsigned char, unsigned __int64 time, \
            Message *message, bool complete);                                                      \
        virtual void Read(DuplicatedObject *, DataSet *dataSet, unsigned char, Message *message, bool); \
    }

SESSION_OPERATIONS(SessionDiscoveryDescriptionOperations);
SESSION_OPERATIONS(SessionInfoOperations);
SESSION_OPERATIONS(SessionStateOperations);
SESSION_OPERATIONS(UserDefinedStateOperations);

// FAKEMATCH: L"SessionDDL.cpp" each time; the library was built without the merging of equal texts
extern const wchar_t g_szSessionDDL2[];
// FAKEMATCH: the third L"SessionDDL.cpp"
extern const wchar_t g_szSessionDDL3[];
// FAKEMATCH: the fourth L"SessionDDL.cpp"
extern const wchar_t g_szSessionDDL4[];

// SessionClass::AddDataSets -- adds the entries for the data sets. The name is invented.
void SessionClass::AddDataSets(int remove)
{
    RootDOClass::AddDataSets(remove);
    if (remove == 0) {
        AddDataSet(1);
        GetDataSet(1)->SetOperations(new (L"SessionDDL.cpp", 0x1c) SessionDiscoveryDescriptionOperations);
        AddDataSet(2);
        GetDataSet(2)->SetOperations(new (g_szSessionDDL2, 0x1d) SessionInfoOperations);
        AddDataSet(3);
        GetDataSet(3)->SetOperations(new (g_szSessionDDL3, 0x1e) SessionStateOperations);
        AddDataSet(4);
        GetDataSet(4)->SetOperations(new (g_szSessionDDL4, 0x1f) UserDefinedStateOperations);
    }
}

} // namespace Quazal
