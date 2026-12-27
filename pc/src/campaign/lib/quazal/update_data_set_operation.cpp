// update_data_set_operation.cpp -- new data for an object
#include "object_operation.h"

namespace Quazal {

// UpdateDataSetOperation::UpdateDataSetOperation -- notes the data of one data set. The name is invented.
UpdateDataSetOperation::UpdateDataSetOperation(DOHandle station, DuplicatedObject *object, unsigned char dataSet,
    Message *message)
    : DOOperation(station, object)
{
    m_bAll = false;
    m_dataSet = dataSet;
    m_pMessage = message;
}

// UpdateDataSetOperation::Trace -- writes nothing.
void UpdateDataSetOperation::Trace()
{
}

// UpdateDataSetOperation::GetKind -- says what happens.
int UpdateDataSetOperation::GetKind()
{
    return KIND_UPDATE_DATA_SET;
}

// UpdateDataSetOperation::GetName -- the name in the trace log.
const wchar_t *UpdateDataSetOperation::GetName()
{
    return L"UpdateDataSet";
}

// UpdateDataSetOperation::TraceDetails -- writes nothing. The name is invented.
void UpdateDataSetOperation::TraceDetails(int event, unsigned int kinds)
{
}

// UpdateDataSetOperation::Concerns -- whether the data are for this data set. The name is invented.
bool UpdateDataSetOperation::Concerns(unsigned char dataSet)
{
    return m_dataSet == dataSet;
}

// UpdateDataSetOperation::UpdateDataSetOperation -- notes the data of all data sets. The name is invented.
UpdateDataSetOperation::UpdateDataSetOperation(DOHandle station, DuplicatedObject *object, Message *message)
    : DOOperation(station, object)
{
    m_bAll = true;
    m_dataSet = 0;
    m_pMessage = message;
}

} // namespace Quazal
