#ifndef SIMPLE_SORT_H
#define SIMPLE_SORT_H

#include "DynamicList.h"

template <typename T>
void simpleSort(DynamicList<T*>& list) {
    for (int end = list.getSize() - 1; end > 0; --end) {
        for (int i = 0; i < end; ++i) {
            if (*list[i + 1] < *list[i]) {
                T* item = list[i];
                list[i] = list[i + 1];
                list[i + 1] = item;
            }
        }
    }
}

#endif
