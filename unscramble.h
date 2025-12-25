#ifndef UNSCRAMBLE_H
#define UNSCRAMBLE_H

#include "word.h"
#include <stdint.h>


void unscramble_clear(uint8_t*data, struct Word_List* word_list);

void unscramble_fuzzy(uint8_t*data, struct Word_List* word_list);


#endif