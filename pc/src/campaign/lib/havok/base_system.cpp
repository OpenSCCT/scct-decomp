// base_system.cpp -- the start of the library's base system
//
// The names in this file are invented.
#include "base_system.h"
#include "error_filter.h"
#include "io/files.h"
#include "pool_memory.h"

extern hkBool hkIsBaseSystemStarted; // 0x1131b420
extern bool hkIsBannerWanted;        // 0x1131b421

void hkPrintBanner()
{
    if (hkIsBannerWanted == true) {
        hkErrorHandlerInstance->getStream()->printf("---------------------------\n");
        hkErrorHandlerInstance->getStream()->printf(" Havok - Build (%d)\n", 20040519);
        hkErrorHandlerInstance->getStream()->printf(" Base system initialized.   \n");
        hkErrorHandlerInstance->getStream()->printf("----------------------------\n");
        hkErrorHandlerInstance->getStream()->flush();
    }
}

void hkStartListener::onStart()
{
}

// Makes the single objects. One that cannot be made yet is tried again after the others.
void hkCreateSingletons()
{
    hkSingletonNode** link = &hkSingletonList;
    hkSingletonNode* node = hkSingletonList;
    hkArray<hkSingletonNode*> delayed;
    while (node) {
        if (*node->m_instance == 0) {
            hkCountedObject* object = node->m_create();
            if (object != 0) {
                *node->m_instance = object;
            } else {
                delayed.pushBack(node);
                node = node->m_next;
                (*link)->m_next = 0;
                *link = node;
                continue;
            }
        }
        link = &node->m_next;
        node = *link;
    }
    while (delayed.getSize() != 0) {
        for (int i = delayed.getSize() - 1; i >= 0; --i) {
            hkSingletonNode* delayedNode = delayed[i];
            hkCountedObject* object = delayedNode->m_create();
            if (object != 0) {
                *delayedNode->m_instance = object;
                *link = delayedNode;
                link = &delayedNode->m_next;
                delayed.removeAt(i);
            }
        }
    }
}

void hkFreeSingletons()
{
    hkArray<hkSingletonNode*> nodes;
    nodes.reserve(16);
    for (hkSingletonNode* node = hkSingletonList; node != 0; node = node->m_next) {
        nodes.pushBack(node);
    }
    for (int i = nodes.getSize() - 1; i >= 0; --i) {
        (*nodes[i]->m_instance)->removeReference();
        *nodes[i]->m_instance = 0;
    }
}

hkCountedObject* hkStartListener::create()
{
    return new hkStartListener;
}

int hkStartBaseSystem()
{
    if (!hkIsBaseSystemStarted) {
        hkMemory::replaceInstance(new hkPoolMemory);
        hkFileSystem::replaceInstance(new hkStdFileSystem);
        hkErrorHandler::replaceInstance(new hkConsoleErrorHandler);
        hkErrorFilter::replaceInstance(new hkDefaultErrorFilter);
        hkCreateSingletons();
        hkStartListener::getInstance()->onStart();
        hkIsBaseSystemStarted = true;
        hkPrintBanner();
    }
    return 0;
}
