#include "unscramble.h"
#include<stdlib.h>

/*
* reads binary data and extracts words
*/
void unscramble_clear(uint8_t*data, struct Word_List* word_list)
{
    //get number of words from first 2 bytes 
    uint16_t num_words = *(uint16_t*)(data+0);
    //get offset to first word record from next 2 bytes 
    uint16_t current_offset = *(uint16_t*)(data + 2);
    //loop through each word 
    for (uint16_t i = 0; i < num_words; i++)
    {
        uint8_t* record = data + current_offset;

        uint8_t record_length = *(record + 0);
        uint16_t next_offset = *(uint16_t*)(record + 1);
        //calculate word length 
        uint32_t word_length = record_length - 3;
       
        char* temp_word = (char*)malloc((word_length + 1)* sizeof(char));

        for (uint32_t j = 0; j < word_length; j++)
        {
            *(temp_word + j) = *(record + 3 + j);
        }
        *(temp_word + word_length) = '\0';

        struct Word word;
        init_word(&word);
        update_word(&word, temp_word, current_offset + 3);
        add_word(word_list, word);

        free(temp_word);

        current_offset = next_offset;

    }
}



/*
*reads fuzzy binary data and extracts words
*/
void unscramble_fuzzy(uint8_t*data, struct Word_List* word_list)
{
    uint16_t num_words = *(uint16_t*)(data+0);
    uint16_t current_offset = *(uint16_t*)(data + 2);
    
    for (uint16_t i = 0; i < num_words; i++)
    {   //points to the current word 
        uint8_t* record = data + current_offset;
        // extract encoded 
        uint8_t record_length = *(record + 0);

        uint16_t encoded_next_offset = *(uint16_t*)(record + 1);
        
        // Calculate word_length using the record_length
        uint32_t word_length = record_length - 3;
        
        char* temp_word = (char*)malloc((word_length + 1)* sizeof(char));
        
        // flip the nyblles of the record_length 
        uint8_t flipped_length = ((record_length & 0x0F) << 4)|((record_length & 0xF0) >> 4);
        
        uint16_t next_offset;
        
        if (word_length == 0) {
            // Empty word: 
            next_offset = encoded_next_offset;
        } else {
            // use the first character to get the decoded first letter
            uint8_t encoded_first_letter = *(record + 3);
            uint8_t first_letter = encoded_first_letter ^ flipped_length;
            
            // Create mask 
            uint16_t mask = (uint16_t)first_letter;
            mask = mask | (mask << 8);
            
            //next_offset using the mask
            next_offset = encoded_next_offset ^ mask;
        }
        for (uint32_t j = 0; j < word_length; j++)
        {
            uint8_t encoded_char = *(record + 3 +j);

            *(temp_word + j) = encoded_char ^ flipped_length;
        }
        *(temp_word + word_length) = '\0';
        
        struct Word word;
        init_word(&word);
        update_word(&word, temp_word, current_offset + 3);
        add_word(word_list, word);
        
        free(temp_word);
        current_offset = next_offset;
        
        
       
        
    }
}