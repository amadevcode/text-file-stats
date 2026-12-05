#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int count_words(FILE *file);
int bytefinder(char character);
void init();

typedef struct
{
    int characters;
    int words;
    int lines;
    int sentences;
}
stats;

stats total;

int main(int argc, char *argv[])
{
    init();
    if (argc != 2)
    {
        printf("Usage: ./stats file.txt\n");
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        printf("Couldn't open the file %s\n", argv[1]);
        return 1;
    }
    total.words = count_words(file);
    float avg_char_per_word = (float) total.characters / total.words;
    float avg_word_per_sentence = (float) total.words / total.sentences;
    if (!(avg_char_per_word >= 0))
    {
        avg_char_per_word = 0;
    }
    if (!(avg_word_per_sentence >= 0))
    {
        avg_char_per_word = 0;
    }
    printf("Words: %i\n"
           "Avg. characters per word: %.2f\n"
           "Avg. words per sentence: %.2f\n"
           "Number of lines: %i\n"
           "Number of sentences: %i\n",
           total.words, avg_char_per_word, avg_word_per_sentence, total.lines, total.sentences);
    fclose(file);
    return 0;
}

void init()
{
    total.characters = 0;
    total.lines = 1;
    total.sentences = 0;
}

int bytefinder(char character)
{
    if ((0b10000000 & character) == 0)
    {
        return 1;
    }
    else if ((0b11100000 & character) == 0b11000000)
    {
        return 2;
    }
    else if ((0b11110000 & character) == 0b11100000)
    {
        return 3;
    }
    else if ((0b11110000 & character) == 0b11110000)
    {
        return 4;
    }
    return 1;
}

int count_words(FILE *file)
{
    int n = 0;
    signed int previous_character;
    signed int character;
    bool word = false;
    int bytes_left = 0;
    // fread(&character, 1, 1, file)
    while ((character = fgetc(file)) != EOF)
    {
        if (isspace(character) == 0 && ispunct(character) == 0)
        {
            if (word == false)
                n++;

            bytes_left += bytefinder(character) - 1;

            if (bytes_left == 0)
                total.characters++;
            else
                bytes_left--;

            word = true;
        }
        else if (character == '.' || character == '!' || character == '?')
        {
            word = false;
            total.sentences++;
        }
        else
        {
            word = false;
        }

        if (character == '\n')
        {
            total.lines++;
            if (previous_character == '-')
            {
                n--;
            }
        }

        previous_character = character;
    }
    return n;
}