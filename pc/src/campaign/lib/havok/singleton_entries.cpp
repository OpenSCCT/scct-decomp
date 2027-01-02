// singleton_entries.cpp -- the entries of the list of objects that exist once. Each start-up function puts one of
// them in front of the list. The create functions name the objects, the entries' own names are invented.
// Every entry has a data section of its own, which the byte gate needs to tell them apart.
#include "singleton.h"

// hkSingletonNode::hkSingletonNode -- puts the entry in front of the list. Invented name.
inline hkSingletonNode::hkSingletonNode(CreateFunction create, hkCountedObject** instance)
    : m_create(create), m_instance(instance)
{
    m_next = hkSingletonList;
    hkSingletonList = this;
}

// VIEW: the create functions and instances, to be joined with the classes that own them
hkCountedObject* createTimerStream();           // 0x4fbff0
hkCountedObject* createObjectNameTable();       // 0x4fc380
hkCountedObject* createStartListener();         // 0x4fdf10
hkCountedObject* createTypeRegistry();          // 0x4fec80: invented name
hkCountedObject* createDebugDisplay();          // 0x5783f0
hkCountedObject* createViewerFactory();         // 0x579e50
hkCountedObject* createSingletonRegistry();     // 0x57ef20
hkCountedObject* createXmlTypes();              // 0x6ee960: invented name

extern hkCountedObject* hkTimerStreamInstance;          // 0x1131b3ec
extern hkCountedObject* hkObjectNameTableInstance;      // 0x1131b3f0
extern hkCountedObject* hkStartListenerInstance;        // 0x1131b41c
extern hkCountedObject* hkTypeRegistryInstance;         // 0x1131b428
extern hkCountedObject* hkDebugDisplayInstance;         // 0x1131bef8
extern hkCountedObject* hkViewerFactoryInstance;        // 0x1131c08c
extern hkCountedObject* hkSingletonRegistryInstance;    // 0x1131c094
extern hkCountedObject* hkXmlTypesInstance;             // 0x1132b4e8

#pragma data_seg(".data$entry1")
static hkSingletonNode hkTimerStreamEntry(createTimerStream, &hkTimerStreamInstance);                          // 0x111cf364
#pragma data_seg(".data$entry2")
static hkSingletonNode hkObjectNameTableEntry(createObjectNameTable, &hkObjectNameTableInstance);              // 0x111cf374
#pragma data_seg(".data$entry3")
static hkSingletonNode hkStartListenerEntry(createStartListener, &hkStartListenerInstance);                    // 0x111cf388
#pragma data_seg(".data$entry4")
static hkSingletonNode hkTypeRegistryEntry(createTypeRegistry, &hkTypeRegistryInstance);                       // 0x111cf394
#pragma data_seg(".data$entry5")
static hkSingletonNode hkDebugDisplayEntry(createDebugDisplay, &hkDebugDisplayInstance);                       // 0x111cf4a4
#pragma data_seg(".data$entry6")
static hkSingletonNode hkViewerFactoryEntry(createViewerFactory, &hkViewerFactoryInstance);                    // 0x111cf4b0
#pragma data_seg(".data$entry7")
static hkSingletonNode hkSingletonRegistryEntry(createSingletonRegistry, &hkSingletonRegistryInstance);        // 0x111cf4c0
#pragma data_seg(".data$entry8")
static hkSingletonNode hkXmlTypesEntry(createXmlTypes, &hkXmlTypesInstance);                                   // 0x111dfe28
#pragma data_seg()
