// cinfo_functions.h -- the functions a class hands to its class description
//
// The class description of CinfoFunctions (0x1131b47c) names the entries: createFunc, initCinfoFunc, destroyCinfoFunc,
// getCinfoFunc, updateFromCinfoFunc. Retail has one set for each class. The template is invented.
#ifndef CAMPAIGN_LIB_HAVOK_CINFO_FUNCTIONS_H
#define CAMPAIGN_LIB_HAVOK_CINFO_FUNCTIONS_H

#include "hk_array.h"
#include "hk_serializable.h"

template<class T> struct hkCinfoFunctionsOf {
    typedef typename T::Cinfo Cinfo;

    // Makes an object from its construction record.
    static void* createFunc(const void* cinfo)
    {
        return new T(*static_cast<const Cinfo*>(cinfo));
    }
    // Makes a construction record with the default values at the place given.
    static void initCinfoFunc(void* cinfo)
    {
        new (cinfo) Cinfo;
    }
    // Frees what a construction record owns.
    static void destroyCinfoFunc(void* cinfo)
    {
        static_cast<Cinfo*>(cinfo)->~Cinfo();
    }
    // Fills a construction record from an object.
    static void getCinfoFunc(const void* object, void* cinfo)
    {
        static_cast<const T*>(object)->getCinfo(*static_cast<Cinfo*>(cinfo));
    }
    // Gives an object the values of a construction record.
    static void updateFromCinfoFunc(void* object, const void* cinfo)
    {
        static_cast<T*>(object)->updateFromCinfo(*static_cast<const Cinfo*>(cinfo));
    }
};

#endif // CAMPAIGN_LIB_HAVOK_CINFO_FUNCTIONS_H
