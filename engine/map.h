#ifndef MAP_H
#define MAP_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// djb2 hash
uint32_t strhash(const char *str) {
  uint32_t h = 5381;
  int c;
  while ((c = *str++)) {
    h = ((h << 5) + h) + c;
  }
  return h;
}
// hashmap
#define CREATE_MAP(type)                                                       \
  typedef struct {                                                             \
    char *key;                                                                 \
    type val;                                                                  \
    bool taken;                                                                \
    bool tomb;                                                                 \
  } type##_mapentry;                                                           \
  typedef struct {                                                             \
    type##_mapentry *entries;                                                  \
    size_t n_entries, cap;                                                     \
  } type##_map;                                                                \
  static inline type##_map type##_map_create(size_t cap) {                     \
    type##_map map;                                                            \
    map.cap = cap;                                                             \
    map.n_entries = 0;                                                         \
    map.entries = calloc(cap, sizeof(type##_mapentry));                        \
    return map;                                                                \
  }                                                                            \
  static uint32_t type##_map_findslot_orfree(type##_map *map, const char *key, \
                                             bool *found) {                    \
    *found = false;                                                            \
    uint32_t ind = strhash(key) % map->cap;                                    \
    uint32_t first = UINT32_MAX;                                               \
    uint32_t start = ind;                                                      \
    do {                                                                       \
      if (!map->entries[ind].taken || map->entries[ind].tomb) {                \
        if (first == UINT32_MAX) {                                             \
          first = ind;                                                         \
        }                                                                      \
      }                                                                        \
      if (map->entries[ind].taken && !map->entries[ind].tomb &&                \
          strcmp(map->entries[ind].key, key) == 0) {                           \
        *found = true;                                                         \
        return ind;                                                            \
      }                                                                        \
      ind = (ind + 1) % map->cap;                                              \
    } while (ind != start);                                                    \
    return first;                                                              \
  }                                                                            \
  static inline bool type##_map_set(type##_map *map, const char *key,          \
                                    type val) {                                \
    bool found;                                                                \
    uint32_t ind = type##_map_findslot_orfree(map, key, &found);               \
    if (found) {                                                               \
      map->entries[ind].val = val;                                             \
      map->entries[ind].tomb = false;                                          \
      return true;                                                             \
    } else if (ind != UINT32_MAX) {                                            \
      if (!map->entries[ind].taken) {                                          \
        map->n_entries++;                                                      \
      }                                                                        \
      map->entries[ind].key = strdup(key);                                     \
      map->entries[ind].val = val;                                             \
      map->entries[ind].taken = true;                                          \
      map->entries[ind].tomb = false;                                          \
      return true;                                                             \
    }                                                                          \
    return false;                                                              \
  }                                                                            \
  static inline type *type##_map_get(type##_map *map, const char *key) {       \
    bool found;                                                                \
    uint32_t ind = type##_map_findslot_orfree(map, key, &found);               \
    if (found) {                                                               \
      return &map->entries[ind].val;                                           \
    }                                                                          \
    return NULL;                                                               \
  }                                                                            \
  void type##_map_destroy(type##_map *map) {                                   \
    for (size_t i = 0; i < map->cap; i++) {                                    \
      if (map->entries[i].taken) {                                             \
        free(map->entries[i].key);                                             \
      }                                                                        \
    }                                                                          \
    free(map->entries);                                                        \
  }                                                                            \
  void type##_map_del(type##_map *map, const char *key) {                      \
    bool found;                                                                \
    uint32_t ind = type##_map_findslot_orfree(map, key, &found);               \
    if (found) {                                                               \
      free(map->entries[ind].key);                                             \
      map->entries[ind].tomb = true;                                           \
      map->entries[ind].taken = false;                                         \
    }                                                                          \
  }                                                                            \
  static inline bool type##_map_resize(type##_map *map, size_t size) {         \
    type##_mapentry *newetr = calloc(size, sizeof(type##_mapentry));           \
    if (!newetr)                                                               \
      return false;                                                            \
    size_t capold = map->cap;                                                  \
    type##_mapentry *oldetr = map->entries;                                    \
    map->entries = newetr;                                                     \
    map->cap = size;                                                           \
    map->n_entries = 0;                                                        \
    for (size_t i = 0; i < capold; i++) {                                      \
      if (oldetr[i].taken && !oldetr[i].tomb) {                                \
        type##_map_set(map, oldetr[i].key, oldetr[i].val);                     \
        free(oldetr[i].key);                                                   \
      }                                                                        \
    }                                                                          \
    free(oldetr);                                                              \
    return true;                                                               \
  }

CREATE_MAP(int);

#endif
