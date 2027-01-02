// package_iterator.cpp -- the iterator over all packages
#include "object_iterator.h"
#include "package.h"

// The iterator that the launcher uses for the packages of the editor: the constructor looks for the first one.
template class TObjectIterator<UPackage>;
