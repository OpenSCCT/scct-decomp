#ifndef CAMPAIGN_CLASSES_STATIC_METHOD_TABLES_H
#define CAMPAIGN_CLASSES_STATIC_METHOD_TABLES_H

struct StaticMethodPrefix {
    const void *methods;
};

#define CLEANUP(Entry, Object, Methods) \
void Entry(void) \
{ \
    ((struct StaticMethodPrefix *)(void *)&Object)->methods = Methods; \
}

#endif
