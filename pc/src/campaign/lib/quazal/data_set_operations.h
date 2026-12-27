// data_set_operations.h -- how a class of duplicated objects reads, writes and tracks one of its data sets
#ifndef CAMPAIGN_QUAZAL_DATA_SET_OPERATIONS_H
#define CAMPAIGN_QUAZAL_DATA_SET_OPERATIONS_H

#include "list.h"
#include "message.h"
#include "net_time.h"
#include "root_object.h"

namespace Quazal {

class DuplicatedObject;
class Operation;

// A part of a duplicated object that is sent as a whole. The names are invented.
class DataSet : public RootObject {
public:
    DataSet();                                                                          // 0x49d560
    ~DataSet();                                                                         // 0x49d570

    // BeforeOperation, AfterOperation -- do nothing for most data sets. The names are invented.
    void BeforeOperation(Operation *) {}
    void AfterOperation(Operation *) {}

    // Forget -- does nothing for most data sets. The name is invented.
    bool Forget(void *context);                                                         // 0x49d5c0
};

// One object of a derived class exists for each data set of each class. The names are invented.
class DataSetOperations : public RootObject {
public:
    virtual ~DataSetOperations() {}                                                     // slot 0
    virtual bool IsBuffered() { return false; }                                         // slot 1: 0x19c8b0
    // slot 2: 0x19c8c0
    virtual unsigned int SendBuffered(DuplicatedObject *, DataSet *, unsigned char, unsigned __int64) { return 0; }
    virtual bool MayUpdate(DuplicatedObject *, DataSet *, unsigned char) { return true; }       // slot 3
    virtual void Write(DuplicatedObject *object, DataSet *dataSet, unsigned char id, unsigned __int64 time, Message *message,
        bool complete) = 0;                                                             // slot 4
    virtual void Read(DuplicatedObject *object, DataSet *dataSet, unsigned char id, Message *message,
        bool complete) = 0;                                                             // slot 5
};

// Decides whether a data set is sent at all. The names are invented.
class DataSetFilter : public RootObject {
public:
    virtual ~DataSetFilter() {}                                                         // slot 0
    virtual bool Passes(DuplicatedObject *object, DataSet *dataSet, unsigned __int64 time) = 0;     // slot 1
    virtual void OnSent(DuplicatedObject *, DataSet *, unsigned __int64, unsigned int) {}           // slot 2: 0x48f170
};

// Holds back a data set that never changes after its object has been made. The name is invented.
class ConstantDataSetFilter : public DataSetFilter {
public:
    virtual bool Passes(DuplicatedObject *, DataSet *, unsigned __int64) { return false; }          // slot 1: 0x48f1b0
};

// Decides whether a data set is sent to a station. The names are invented.
class StationFilter : public RootObject {
public:
    virtual ~StationFilter() {}                                                         // slot 0
    virtual bool Passes(DuplicatedObject *object, DataSet *dataSet, unsigned __int64 time, void *station) = 0;      // slot 1
    virtual void OnSent(DuplicatedObject *object, DataSet *dataSet, unsigned __int64 time, void *station) = 0;      // slot 2

    void SetUpdateCount(unsigned int count) { m_updateCount = count; }                  // 0x4a0eb0

private:
    unsigned int m_updateCount;     // +0x04
};

// The entry of a class for one of its data sets. The names are invented.
class DataSetEntry : public RootObject {
public:
    DataSetEntry();                                                                     // 0x4a1ea0
    ~DataSetEntry();                                                                    // 0x4a1ae0

    void Write(DuplicatedObject *object, DataSet *dataSet, unsigned char id, unsigned __int64 time, Message *message);       // 0x4a0ec0
    Message *MakeMessage(DuplicatedObject *object, DataSet *dataSet, unsigned char id, unsigned __int64 time);      // 0x4a0fa0
    void WriteChecked(DuplicatedObject *object, DataSet *dataSet, unsigned char id, void *station,
        Message *message);                                                              // 0x4a1890
    void ReadChecked(DuplicatedObject *object, DataSet *dataSet, unsigned char id, Message *message);    // 0x4a0ef0
    void Read(DuplicatedObject *object, DataSet *dataSet, unsigned char id, Message *message);          // 0x4a0f40
    void SetOperations(DataSetOperations *operations);                                  // 0x4a0f70
    void Update(DuplicatedObject *object, DataSet *dataSet, unsigned char id, unsigned __int64 time);               // 0x4a1c60
    void AddStationFilter(StationFilter *filter);                                       // 0x4a20f0
    void AddUpdateFilter(DataSetFilter *filter);                                        // 0x4a2130

private:
    List<DataSetFilter *> m_updateFilters;  // +0x00
    List<StationFilter *> m_stationFilters; // +0x10
    DataSetOperations *m_pOperations;   // +0x20
    unsigned int m_updateCount;     // +0x24
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DATA_SET_OPERATIONS_H
