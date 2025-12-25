#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "word.h"

//utility functions
/*
*counts characters in a string
*/

uint32_t strlength( const char* const word )
{
    uint32_t length = 0;

    while (word[length] != '\0')
    {
        length++;
    }
    return length;
}
/*
*copies string from source to destination 
*/

void strcopy( char* const destination, const char* const source )
{
    int i = 0;

    while (true)
    {
        destination[i] = source[i];
        if(destination[i] == '\0') break;
        i++;
    }

    
}

//word functions
/*
*initializrs a word struct
*/

void init_word( struct Word *word )
{
    word->word = NULL;
    word->offset = 0;

}
/*
*updates a word with new string and offset 
free old memory if needed, allocates new memory, and copies the 
string 
*/

void update_word( struct Word* word, const char* const wrd, uint16_t offset )
{
    if(word->word != NULL)
    {
        free(word->word);

    }
    uint32_t length = strlength(wrd);
    
    word->word = (char*)malloc((length + 1)* sizeof(char));


    strcopy(word->word, wrd);

    word->offset = offset;
}
/*
*prints a word in the format 
*/


void display_word( FILE* out, struct Word word )
{
    fprintf(out, "%-20s @ Offset: %02x\n", word.word, word.offset);

}
/*
*frees the dynamically allocated memory in word
*/


void free_word( struct Word word )
{
    if(word.word != NULL)
    {
        free(word.word);
    }
}

//word list functions
/*
*creates a word_list 
*/

void init_list( struct Word_List *word_list, uint16_t size )
{
    word_list->words = (struct Word*)malloc(size * sizeof(struct Word));


    word_list->size = size;

    word_list->count = 0;
    for (uint16_t i = 0; i< size; i++)
    {
        init_word(&(word_list-> words[i]));
    }

    
}
/*
* adds a word to the list, while also doubling the cpacity if needed
*/


void add_word( struct Word_List *word_list, struct Word word )
{
    if(word_list->count == word_list->size)
    {
       word_list->size *= 2;
       word_list->words = (struct Word*)realloc(word_list->words, word_list->size * sizeof(struct Word));

       assert(word_list->words != NULL);



    }
    
    word_list->words[word_list->count] = word;
    word_list->count++;




}
/*
*returns a copy of the word at given index 
*/

struct Word get_word_at_index( struct Word_List word_list, uint16_t index )
{
    struct Word result;
    init_word(&result);
    
    if(index < word_list.count)
    {
        
        update_word(&result, word_list.words[index].word, word_list.words[index].offset);
    }
    else
    {
        
        update_word(&result, "Word Not Found", 0);
    }
    
    return result;
}
/*
*frees all wprds in the list amd the list itslef 
*/


void free_list( struct Word_List word_list )
{
    for (uint16_t i = 0; i < word_list.count; i++)
    {
        free_word(word_list.words[i]);
    }
    free(word_list.words);
}
/*
*displays all words in the list 
*/


void display_words( FILE* out, struct Word_List word_list )
{
    for (uint16_t i = 0; i < word_list.count; i++)
    {
        display_word(out, word_list.words[i]);
    }
}