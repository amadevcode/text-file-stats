#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

int count_words(FILE *file);
int bytefinder(char character);
const char *evaluate_readability(float *readability);
void init();

typedef struct
{
    int characters;
    int words;
    int lines;
    int sentences;
    int paragraphs;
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
        avg_word_per_sentence = 0;
    }
    float coleman_liau = 100 - ((0.0588 * ((float) total.characters / total.words * 100) - 0.296 * ((float) total.sentences / total.words * 100) - 15.8) / 16 * 100);
    float ari = 100 - ((4.71 * avg_char_per_word + 0.5 * avg_word_per_sentence - 21.43) / 14 * 100);
    if (avg_char_per_word == 0 && avg_word_per_sentence == 0)
    {
        ari = 100;
    }
    if (isnan(coleman_liau) || isinf(coleman_liau))
    {
        coleman_liau = 100;
    }
    printf("Words: %i\n"
           "Avg. characters per word: %.2f\n"
           "Avg. words per sentence: %.2f\n"
           "Number of lines: %i\n"
           "Number of sentences: %i\n"
           "Number of paragraphs: %i\n"
           "Readability (ARI formula): %.2f (%s)\n"
           "Readability (Coleman-Liau formula): %.2f (%s)\n",
           total.words, avg_char_per_word, avg_word_per_sentence, total.lines, total.sentences, total.paragraphs, ari, evaluate_readability(&ari), coleman_liau, evaluate_readability(&coleman_liau));
    fclose(file);
    return 0;
}

void init()
{
    total.characters = 0;
    total.lines = 1;
    total.sentences = 0;
    total.paragraphs = 0;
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
    bool btw_par = false;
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
            btw_par = false;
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
                n--;
            else if (previous_character == '\n' && !btw_par && total.characters != 0)
            {
                total.paragraphs++;
                btw_par = true;
            }
        }

        previous_character = character;
    }

    if (previous_character && !btw_par)
    {
        total.paragraphs++;
    }

    if (total.characters == 0)
    {
        total.paragraphs = 0;
    }
    return n;
}

const char *evaluate_readability(float *readability)
{
    if (*readability > 100) *readability = 100;
    else if (*readability < 0) *readability = 0;

    if (*readability > 85) return "Very Easy";
    else if (*readability > 70) return "Easy";
    else if (*readability > 55) return "Standard";
    else if (*readability > 40) return "Medium";
    else if (*readability > 30) return "Advanced";
    else if (*readability > 20) return "Difficult";
    else if (*readability > 10) return "Very Difficult";
    else if (*readability > 3) return "Dauntingly Difficult";
    else if (*readability >= 0) return "Intensely Technical";
    else return "";
}
