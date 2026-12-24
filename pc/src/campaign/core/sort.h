// sort.h -- the sorting function of the C runtime behind the engine's name
#ifndef CAMPAIGN_CORE_SORT_H
#define CAMPAIGN_CORE_SORT_H

void appQsort(void *Base, INT Num, INT Width, INT (*Compare)(const void *A, const void *B));  // 0x3caf10

#endif // CAMPAIGN_CORE_SORT_H
