#include "word.h"
#include "unscramble.h"
#include <stdio.h>
#include <stdlib.h>





int main(int argc, char **argv)
{

	if ( argc != 3 )
	{
		fprintf(stderr, "Usage: %s <input file> <output file>\n", *(argv + 0));

		exit(1);
	}

	FILE* in = fopen( *(argv + 1), "r" );
	if (in == NULL)
	{
		fprintf(stderr, "Error opening input file\n");
		exit(1);
	}
	FILE *out = fopen( *(argv + 2), "w" );
	if (out == NULL)
	{
		fprintf(stderr, "Error opening output file\n");
		fclose(in);
		exit(1);
	}

	uint32_t num_bytes;
	fscanf(in, "%u", &num_bytes);

	char data_filename[256];
	fscanf(in, "%s", data_filename);
	char mode[10];
	fscanf(in, "%s", mode);


	fprintf(out, "Bytes in file:\t%u\n", num_bytes);
	fprintf(out, "Name of file:\t%s\n", data_filename);
	fprintf(out, "Clear|Fuzzy:\t%s\n", mode);


	uint8_t* data = (uint8_t*)malloc(num_bytes * sizeof(uint8_t));
	if (data == NULL)
	{
		fprintf(stderr, "Error allocating memory for data\n");
		fclose(in);
		fclose(out);
		exit(1);
	}

	FILE* binary_file = fopen(data_filename, "rb");
	if (binary_file == NULL)
	{
		fprintf(stderr, "Error opening binary file\n");
		free(data);
		fclose(in);
		fclose(out);
		exit(1);
	}

	size_t bytes_read = fread(data, sizeof(uint8_t), num_bytes, binary_file);
	if (bytes_read != num_bytes)
	{
		fprintf(stderr, "Error reading binary data\n");
		free(data);
		fclose(binary_file);
		fclose(in);
		fclose(out);
		exit(1);
	}
	fclose(binary_file);

	uint16_t num_words = *(uint16_t*)(data + 0);
	struct Word_List word_list;
	word_list.words = NULL;
	word_list.size = 0;
	word_list.count = 0;
	init_list(&word_list, num_words);


	if(*(mode + 0) == 'c')
	{
		unscramble_clear(data, &word_list);
	}
	else if (*(mode + 0 )== 'f')
	{
		unscramble_fuzzy(data, &word_list);
	}
	else
	{
		fprintf(stderr, "Unknown mode: %s\n", mode);
        free(data);
        free_list(word_list);
        fclose(in);
        fclose(out);
        exit(1);
	}

	display_words(out, word_list);

	free(data);
	free_list(word_list);
	fclose(in);
	fclose(out);

	return 0;
}


