// data_source.cpp -- makes the stage that takes the bytes of a resource from a file or from memory

#include "data_source.h"

// EndDataSources: ends both kinds of source
void EndDataSources()
{
    EndMemorySources();
    EndStreams();
}

// CreateDataSource: makes the source that fits the place of the data
int CreateDataSource(DataSource **source, const SourceData *data, tdstBlockResourceMem *resource)
{
    if (data->is_external) {
        return CreateStream(source, data, resource);
    }
    return CreateMemorySource(source, data, resource);
}

// DestroyDataSource: every source knows the function that frees it
void DestroyDataSource(DataSource **source)
{
    (*source)->destroy(source);
}

// DataSource::Open: a data source is the first stage and takes no source
int DataSource::Open(MixSource *source)
{
    return MIX_NO_INPUT;
}

// DataSource::Reopen: a data source is the first stage and takes no source
int DataSource::Reopen(MixSource *source, int input)
{
    return 0;
}

// DataSource::Close: a data source is the first stage and takes no source
int DataSource::Close(int input)
{
    return 0;
}

// DataSource::~DataSource
DataSource::~DataSource()
{
}
