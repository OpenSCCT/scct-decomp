// data_set_entry.cpp -- the entry of a class for one of its data sets, from DOCoreTypes.cpp
#include "clock.h"
#include "obj_dup_protocol.h"

namespace Quazal {

// DataSetEntry::Write -- appends the data set to a message. The name is invented.
void DataSetEntry::Write(DuplicatedObject *object, DataSet *dataSet, unsigned char id, unsigned __int64 time, Message *message)
{
    m_pOperations->Write(object, dataSet, id, time, message, false);
}

// DataSetEntry::ReadChecked -- takes the data set from a message if it is there. The name is invented.
void DataSetEntry::ReadChecked(DuplicatedObject *object, DataSet *dataSet, unsigned char id, Message *message)
{
    bool present = true;
    *message >> present;
    if (present) {
        m_pOperations->Read(object, dataSet, id, message, true);
    }
}

// DataSetEntry::Read -- takes the data set from a message. The name is invented.
void DataSetEntry::Read(DuplicatedObject *object, DataSet *dataSet, unsigned char id, Message *message)
{
    m_pOperations->Read(object, dataSet, id, message, false);
}

// DataSetEntry::SetOperations -- takes the object that handles the data set. The name is invented.
void DataSetEntry::SetOperations(DataSetOperations *operations)
{
    delete m_pOperations;
    m_pOperations = operations;
}

// DataSetEntry::MakeMessage -- makes the message that carries the data set. The name is invented.
Message *DataSetEntry::MakeMessage(DuplicatedObject *object, DataSet *dataSet, unsigned char id, unsigned __int64 time)
{
    DOHandle handle(object->GetHandle().GetValue());
    Message *message = ObjDupProtocol::GetInstance()->MakeUpdate(handle, id);
    m_pOperations->Write(object, dataSet, id, time, message, false);
    return message;
}

// DataSetEntry::WriteChecked -- appends the data set to a message unless a filter holds it back. The name is invented.
void DataSetEntry::WriteChecked(DuplicatedObject *object, DataSet *dataSet, unsigned char id, void *station,
    Message *message)
{
    bool present = true;
    unsigned __int64 time = SharedTime::GetNow();
    List<StationFilter *>::iterator filter;
    for (filter = m_stationFilters.begin(); filter != m_stationFilters.end() && present; ++filter) {
        if (!(*filter)->Passes(object, dataSet, time, station)) {
            present = false;
        }
    }
    *message << present;
    if (present) {
        m_pOperations->Write(object, dataSet, id, time, message, true);
        for (filter = m_stationFilters.begin(); filter != m_stationFilters.end(); ++filter) {
            (*filter)->OnSent(object, dataSet, time, station);
        }
    }
}

// DataSetEntry::~DataSetEntry -- deletes the filters and the operations.
DataSetEntry::~DataSetEntry()
{
    while (m_stationFilters.size() != 0) {
        delete m_stationFilters.front();
        m_stationFilters.pop_front();
    }
    while (m_updateFilters.size() != 0) {
        delete m_updateFilters.front();
        m_updateFilters.pop_front();
    }
    delete m_pOperations;
}

// DataSetEntry::Update -- sends the data set to the stations that may have it. The name is invented.
void DataSetEntry::Update(DuplicatedObject *object, DataSet *dataSet, unsigned char id, unsigned __int64 time)
{
    m_updateCount++;
    List<DataSetFilter *>::iterator filter;
    filter = m_updateFilters.begin();
    while (filter != m_updateFilters.end()) {
        if (!(*filter)->Passes(object, dataSet, time)) {
            return;
        }
        ++filter;
    }
    ObjectSet stations(1);
    if (m_pOperations->IsBuffered()) {
        unsigned int count = m_pOperations->SendBuffered(object, dataSet, id, time);
        filter = m_updateFilters.begin();
        while (filter != m_updateFilters.end()) {
            (*filter)->OnSent(object, dataSet, time, count);
            ++filter;
        }
        return;
    }
    List<StationFilter *>::iterator stationFilter;
    stationFilter = m_stationFilters.begin();
    while (stationFilter != m_stationFilters.end()) {
        (*stationFilter)->SetUpdateCount(m_updateCount);
        ++stationFilter;
    }
    ObjectSet::ObjectMap::iterator duplica = object->GetDuplicas()->Begin();
    ObjectSet::ObjectMap::iterator end = object->GetDuplicas()->End();
    while (duplica != end) {
        DuplicatedObject *station = (*duplica).second;
        bool passes = true;
        stationFilter = m_stationFilters.begin();
        while (stationFilter != m_stationFilters.end()) {
            if (!(*stationFilter)->Passes(object, dataSet, time, station)) {
                passes = false;
            }
            ++stationFilter;
        }
        if (passes) {
            stations.Add(station);
            stationFilter = m_stationFilters.begin();
            while (stationFilter != m_stationFilters.end()) {
                (*stationFilter)->OnSent(object, dataSet, time, station);
                ++stationFilter;
            }
        }
        ++duplica;
    }
    unsigned int count = stations.GetCount();
    if (count > 0) {
        Message *message = MakeMessage(object, dataSet, id, time);
        object->Send(&stations, message, m_pOperations->MayUpdate(object, dataSet, id));
        delete message;
        filter = m_updateFilters.begin();
        while (filter != m_updateFilters.end()) {
            (*filter)->OnSent(object, dataSet, time, count);
            ++filter;
        }
    }
}

// DataSetEntry::DataSetEntry -- makes an entry without filters.
DataSetEntry::DataSetEntry()
{
    m_updateCount = 0;
    m_pOperations = 0;
}

// DataSetEntry::AddStationFilter -- adds a condition for each station. The name is invented.
void DataSetEntry::AddStationFilter(StationFilter *filter)
{
    m_stationFilters.push_back(filter);
}

// DataSetEntry::AddUpdateFilter -- adds a condition for the whole data set. The name is invented.
void DataSetEntry::AddUpdateFilter(DataSetFilter *filter)
{
    m_updateFilters.push_back(filter);
}

} // namespace Quazal
