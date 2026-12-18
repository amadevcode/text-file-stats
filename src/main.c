#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int byte_finder(const int character);
int count_words(FILE* file);
const char* evaluate_readability(float* readability);
void print_stats(char* args[], int argc);
bool verify_flag(char* arg);

/* Show the stats */
void csv_stats(FILE* file);
void json_stats(FILE* file);
void terminal_stats();
void text_stats(FILE* file);
void web_stats();
void yaml_stats(FILE* file);

/**
 * \brief             All stats of the file
 */
typedef struct {
    int characters;              /*!< Number of characters in the file */
    int words;                   /*!< Number of words in the file */
    int lines;                   /*!< Number of lines in the file */
    int sentences;               /*!< Number of sentences in the file */
    int paragraphs;              /*!< Number of paragraphs in the file */
    float ari;                   /*!< Readability score of the file with ARI formula */
    float coleman_liau;          /*!< Readability score of the file with Coleman-Liau
                                 formula */
    float avg_char_per_word;     /*!< Average characters per word */
    float avg_word_per_sentence; /*!< Average words per sentences */
} stats_t;

/**
 * \brief             Inidcate which stat the user wants to print
 */
typedef struct {
    bool characters;   /*!< Character flag indicator */
    bool words;        /*!< Word flag indicator */
    bool lines;        /*!< Line flag indicator */
    bool sentences;    /*!< Sentence flag indicator */
    bool paragraphs;   /*!< Paragraph flag indicator */
    bool ari;          /*!< ARI readability score flag indicator */
    bool coleman_liau; /*!< Coleman-Liau readability score flag indicator */
} stats_present_t;

stats_t file_stats = {
    .characters = 0,
    .words = 0,
    .lines = 1,
    .sentences = 0,
    .paragraphs = 0,
    .coleman_liau = 0,
    .ari = 0,
    .avg_char_per_word = 0,
    .avg_word_per_sentence = 0,
};

stats_present_t stats_present = {
    .characters = false,
    .words = false,
    .lines = false,
    .sentences = false,
    .paragraphs = false,
    .ari = false,
    .coleman_liau = false,
};

int
main(int argc, char* argv[]) {
    FILE* file = NULL;
    char *arg = argv[0], *previous_arg = "";

    if (argc < 2) {
        fprintf(stderr, "Usage: ./stats <file> [options]");
        return 1;
    }

    for (int idx = 1; idx < argc; idx++) {
        arg = argv[idx];
        if (strcmp(arg, "-h") == 0 || strcmp(arg, "--help") == 0) {
            previous_arg = arg;
            printf("Usage: ./stats <file> [options]\n\nOPTIONS\n"
                   "\t-c, --chars     Show the number of characters in a file\n"
                   "\t-w, --words     Show the number of words in a file\n"
                   "\t-l, --lines     Show the number of lines in a file\n"
                   "\t-s, --sen       Show the number of sentences in a file\n"
                   "\t-p, --par       Show the number of paragraphs in a file\n"
                   "\t--ari           Calculate the readability of a file with the ARI formula\n"
                   "\t--col           Calculate the readability of a file with the Coleman-Liau formula\n"
                   "\t--all           Show all of the stats of the file\n"
                   "\t--no-terminal   Print all the stats directly in the terminal\n"
                   "\t--text [file]   Print all the stats in a .txt file\n"
                   "\t--json [file]   Show all the stats in a .json file\n"
                   "\t--csv [file]    Show all the stats in a .csv file\n"
                   "\t--yaml [file]   Show all the stats in a .yml file\n"
                   "\t--web [folder]  Show all the stats in a web interface\n"
                   "\n");
            if (file != NULL) {
                fclose(file);
            }
            return 1;
        } else if (verify_flag(arg)) {
            previous_arg = arg;
            argv[idx] = "";
        } else if (verify_flag(previous_arg)) {
            previous_arg = arg;
        } else if (file == NULL) {
            previous_arg = arg;
            file = fopen(arg, "r");
            if (file != NULL) {
                argv[idx] = "";
            }
        }
    }

    if (file == NULL) {
        fprintf(stderr, "Error: Couldn't open the file\n");
        return 1;
    }

    file_stats.words = count_words(file);
    file_stats.avg_char_per_word = (float)file_stats.characters / file_stats.words;
    file_stats.avg_word_per_sentence = (float)file_stats.words / file_stats.sentences;

    if (!(file_stats.avg_char_per_word >= 0)) {
        file_stats.avg_char_per_word = 0;
    }
    if (!(file_stats.avg_word_per_sentence >= 0)) {
        file_stats.avg_word_per_sentence = 0;
    }

    /* Readability tests */
    file_stats.coleman_liau = 100
                              - ((0.0588 * ((float)file_stats.characters / file_stats.words * 100)
                                  - 0.296 * ((float)file_stats.sentences / file_stats.words * 100) - 15.8)
                                 / 16 * 100);
    file_stats.ari = 100
                     - ((4.71 * file_stats.avg_char_per_word + 0.5 * file_stats.avg_word_per_sentence - 21.43) / 14
                        * 100);

    if (isnan(file_stats.ari) || isinf(file_stats.ari)) {
        file_stats.ari = 100;
    }
    if (isnan(file_stats.coleman_liau) || isinf(file_stats.coleman_liau)) {
        file_stats.coleman_liau = 100;
    }

    /* Show the stats */
    if (argc == 2) {
        print_stats((char*[]){"--words", "--sen", "--par", "--col"}, 4);
        printf("\nTip: You can do | ./stats <file> [option] | if you want to "
               "select the stats to show\n");
    } else {
        print_stats(argv, argc);
    }

    fclose(file);
    return 0;
}

/**
 * \brief             Prints the stats of the file
 * \param[in]         args: Arguments of the command
 * \param[in]         argc: Number of arguments of the command
 */
void
print_stats(char* args[], int argc) {
    char *arg, *all_stats[] = {"-w", "-c", "-l", "-s", "-p", "--ari", "--col"};
    FILE* file;
    bool show_in_terminal = true;
    for (int idx = 0; idx < argc; idx++) {
        arg = args[idx];
        if (arg != NULL && idx + 1 < argc && strchr(args[idx + 1], '.') == strrchr(args[idx + 1], '.')
            && strchr(args[idx + 1], '.') != NULL) {
            file = fopen(args[idx + 1], "wx");
            if (file == NULL) {
                file = fopen("file.txt", "w");
            }
            if (strcmp(arg, "--no-terminal") == 0) {
                show_in_terminal = false;
            } else if (strcmp(arg, "--text") == 0) {
                text_stats(file);
            } else if (strcmp(arg, "--json") == 0) {
                json_stats(file);
            } else if (strcmp(arg, "--csv") == 0) {
                csv_stats(file);
            } else if (strcmp(arg, "--yaml") == 0) {
                yaml_stats(file);
            }
        } else if (strcmp(arg, "--web") == 0) {
            web_stats();
        } else {
            continue;
        }
    }
    if (show_in_terminal) {
        terminal_stats();
    }
}

/**
 * \brief             Verify the flag of the command
 * \param[in]         arg: Argument to verify
 * \return            Returns true if a flag corresponds or false if not
 */
bool
verify_flag(char* arg) {
    if (strcmp(arg, "--words") == 0 || strcmp(arg, "-w") == 0) {
        stats_present.words = true;
        return true;
    } else if (strcmp(arg, "--chars") == 0 || strcmp(arg, "-c") == 0) {
        stats_present.characters = true;
        return true;
    } else if (strcmp(arg, "--lines") == 0 || strcmp(arg, "-l") == 0) {
        stats_present.lines = true;
        return true;
    } else if (strcmp(arg, "--sen") == 0 || strcmp(arg, "-s") == 0) {
        stats_present.sentences = true;
        return true;
    } else if (strcmp(arg, "--par") == 0 || strcmp(arg, "-p") == 0) {
        stats_present.paragraphs = true;
        return true;
    } else if (strcmp(arg, "--ari") == 0) {
        stats_present.ari = true;
        return true;
    } else if (strcmp(arg, "--col") == 0) {
        stats_present.coleman_liau = true;
        return true;
    }
    return false;
}

/**
 * \brief             Detect the size of an UTF-8 character
 * \param[in]         character: Character for which the size must be determined
 * \return            Returns the size in bytes of an UTF-8 character
 */
int
byte_finder(const int character) {
    if ((0b10000000 & character) == 0) {
        return 1;
    } else if ((0b11100000 & character) == 0b11000000) {
        return 2;
    } else if ((0b11110000 & character) == 0b11100000) {
        return 3;
    } else if ((0b11110000 & character) == 0b11110000) {
        return 4;
    }
    return 1;
}

/**
 * \brief             Count the total number of words in a file
 * \note              Also counts paragraphs, lines, characters and sentences
 * \param[in]         file: The file for which the stats will be returned
 * \param[out]        file: The file to read
 * \return            Returns the total number of words in a file
 */
int
count_words(FILE* file) {
    if (file == NULL) {
        return 0;
    }

    int n_of_words = 0;
    int bytes_left = 0;
    signed int previous_character = 0, character = 0;
    bool in_word = false;
    bool btw_par = false;

    while ((character = fgetc(file)) != EOF) {
        if ((!isspace(character) && !ispunct(character)) || character == '-') {
            /* Word beginning detected */
            if (in_word == false && character != '-') {
                n_of_words++;
            }

            /* Detect if the letter takes multiple bytes */
            bytes_left += byte_finder(character) - 1;

            /* detect whether it is a continuation of a multi-byte character */
            if (bytes_left == 0) {
                file_stats.characters++;
            } else {
                bytes_left--;
            }

            in_word = true;
            btw_par = false;
            /* Detect the end of a sentence */
        } else if ((character == '.' || character == '!' || character == '?') && previous_character != '.'
                   && previous_character != '!' && previous_character != '?') {
            in_word = false;
            file_stats.sentences++;
        } else {
            in_word = false;
        }

        /* Newline */
        if (character == '\n' || isspace(character)) {
            if (character == '\n') {
                file_stats.lines++;
            }

            /* Continuation of a word, remove the added word */
            if (previous_character == '-') {
                n_of_words--;
                /* New paragraph */
            } else if (previous_character == '\n' && !btw_par && file_stats.characters != 0) {
                file_stats.paragraphs++;
                btw_par = true;
            }
        }

        previous_character = character;
    }

    /* End of a paragraph at the end of the file */
    if (previous_character && !btw_par) {
        file_stats.paragraphs++;
    }

    /* Set the paragraph count to 0 if there is only newlines */
    if (file_stats.characters == 0) {
        file_stats.paragraphs = 0;
    }

    if (n_of_words < 0) {
        n_of_words = 0;
    }

    return n_of_words;
}

/**
 * \brief           Evaluates the readability level from a numeric score
 * \param[in]       readability: The score to be evaluated
 * \param[out]      readability: Resets the readability score to between 0 and
 * 100
 * \return          Returns a string that describes the readability score
 */
const char*
evaluate_readability(float* readability) {
    if (*readability > 100) {
        *readability = 100;
    } else if (*readability < 0) {
        *readability = 0;
    }

    if (*readability > 85) {
        return "Very Easy";
    } else if (*readability > 70) {
        return "Easy";
    } else if (*readability > 55) {
        return "Standard";
    } else if (*readability > 40) {
        return "Medium";
    } else if (*readability > 30) {
        return "Advanced";
    } else if (*readability > 20) {
        return "Difficult";
    } else if (*readability > 10) {
        return "Very Difficult";
    } else if (*readability > 3) {
        return "Dauntingly Difficult";
    } else if (*readability >= 0) {
        return "Intensely Technical";
    } else {
        return "";
    }
}

/**
 * \brief             Prints the stats of the file in the terminal
 */
void
terminal_stats() {
    if (stats_present.words) {
        printf("Words: %i\n", file_stats.words);
    }
    if (stats_present.characters) {
        printf("Number of characters: %i\n", file_stats.characters);
    }
    if (stats_present.lines) {
        printf("Number of lines: %i\n", file_stats.lines);
    }
    if (stats_present.sentences) {
        printf("Number of sentences: %i\n", file_stats.sentences);
    }
    if (stats_present.paragraphs) {
        printf("Number of paragraphs: %i\n", file_stats.paragraphs);
    }
    if (stats_present.ari) {
        printf("Readability (ARI formula): %.2f (%s)\n", file_stats.ari, evaluate_readability(&file_stats.ari));
    }
    if (stats_present.coleman_liau) {
        printf("Readability (Coleman-Liau formula): %.2f (%s)\n", file_stats.coleman_liau,
               evaluate_readability(&file_stats.coleman_liau));
    }
}

/**
 * \brief             Prints the stats of the file in a txt file
 * \param[in]         file: File to write the stats
 */
void
text_stats(FILE* file) {
    fprintf(file, "STATS OF A FILE\n\n");
    if (stats_present.ari) {
        fprintf(file, "\tReadability (ARI formula): %.2f (%s)\n", file_stats.ari,
                evaluate_readability(&file_stats.ari));
    }
    if (stats_present.coleman_liau) {
        fprintf(file, "\tReadability (Coleman-Liau formula): %.2f (%s)\n", file_stats.coleman_liau,
                evaluate_readability(&file_stats.coleman_liau));
    }
    if (stats_present.characters) {
        fprintf(file, "\tNumber of characters: %i\n", file_stats.characters);
    }
    if (stats_present.words) {
        fprintf(file, "\tNumber of words: %i\n", file_stats.words);
    }
    if (stats_present.sentences) {
        fprintf(file, "\tNumber of sentences: %i\n", file_stats.sentences);
    }
    if (stats_present.lines) {
        fprintf(file, "\tNumber of lines: %i\n", file_stats.lines);
    }
    if (stats_present.paragraphs) {
        fprintf(file, "\tNumber of paragraphs: %i\n", file_stats.paragraphs);
    }
}

/**
 * \brief             Prints the stats of the file in a json file
 * \param[in]         file: File to write the stats
 */
void
json_stats(FILE* file) {
    fprintf(file, "{\n\t\"stats\" : {");
    if (stats_present.ari) {
        fprintf(file, "\n\t\t\"Readability (ARI formula) (%s)\" : %.2f,", evaluate_readability(&file_stats.ari),
                file_stats.ari);
    }
    if (stats_present.coleman_liau) {
        fprintf(file, "\n\t\t\"Readability (Coleman-Liau formula) (%s)\" : %.2f,",
                evaluate_readability(&file_stats.coleman_liau), file_stats.coleman_liau);
    }
    if (stats_present.characters) {
        fprintf(file, "\n\t\t\"Number of characters\" : %i,", file_stats.characters);
    }
    if (stats_present.words) {
        fprintf(file, "\n\t\t\"Number of words\" : %i,", file_stats.words);
    }
    if (stats_present.sentences) {
        fprintf(file, "\n\t\t\"Number of sentences\" : %i,", file_stats.sentences);
    }
    if (stats_present.lines) {
        fprintf(file, "\n\t\t\"Number of lines\" : %i,", file_stats.lines);
    }
    if (stats_present.paragraphs) {
        fprintf(file, "\n\t\t\"Number of paragraphs\" : %i,", file_stats.paragraphs);
    }
    fseek(file, -1, SEEK_CUR);
    fprintf(file, "\n\t}\n}");
}

/**
 * \brief             Prints the stats of the file in a csv file
 * \param[in]         file: File to write the stats
 */
void
csv_stats(FILE* file) {
    if (stats_present.ari) {
        fprintf(file, "Readability (ARI formula),");
    }
    if (stats_present.coleman_liau) {
        fprintf(file, "Readability (Coleman-Liau formula),");
    }
    if (stats_present.characters) {
        fprintf(file, "Number of characters,");
    }
    if (stats_present.words) {
        fprintf(file, "Number of words,");
    }
    if (stats_present.sentences) {
        fprintf(file, "Number of sentences,");
    }
    if (stats_present.lines) {
        fprintf(file, "Number of lines,");
    }
    if (stats_present.paragraphs) {
        fprintf(file, "Number of paragraphs,");
    }

    fprintf(file, "\n");

    if (stats_present.ari) {
        fprintf(file, "%.2f (%s),", file_stats.ari, evaluate_readability(&file_stats.ari));
    }
    if (stats_present.coleman_liau) {
        fprintf(file, "%.2f (%s),", file_stats.coleman_liau, evaluate_readability(&file_stats.coleman_liau));
    }
    if (stats_present.characters) {
        fprintf(file, "%i,", file_stats.characters);
    }
    if (stats_present.words) {
        fprintf(file, "%i,", file_stats.words);
    }
    if (stats_present.sentences) {
        fprintf(file, "%i,", file_stats.sentences);
    }
    if (stats_present.lines) {
        fprintf(file, "%i,", file_stats.lines);
    }
    if (stats_present.paragraphs) {
        fprintf(file, "%i,", file_stats.paragraphs);
    }
}

/**
 * \brief             Prints the stats of the file in a yaml file
 * \param[in]         file: File to write the stats
 */
void
yaml_stats(FILE* file) {
    fprintf(file, "stats:");
    if (stats_present.ari) {
        fprintf(file, "\n  \"Readability (ARI formula) (%s)\": %.2f", evaluate_readability(&file_stats.ari),
                file_stats.ari);
    }
    if (stats_present.coleman_liau) {
        fprintf(file, "\n  \"Readability (Coleman-Liau formula) (%s)\": %.2f",
                evaluate_readability(&file_stats.coleman_liau), file_stats.coleman_liau);
    }
    if (stats_present.characters) {
        fprintf(file, "\n  \"Number of characters\": %i", file_stats.characters);
    }
    if (stats_present.words) {
        fprintf(file, "\n  \"Number of words\": %i", file_stats.words);
    }
    if (stats_present.sentences) {
        fprintf(file, "\n  \"Number of sentences\": %i", file_stats.sentences);
    }
    if (stats_present.lines) {
        fprintf(file, "\n  \"Number of lines\": %i", file_stats.lines);
    }
    if (stats_present.paragraphs) {
        fprintf(file, "\n  \"Number of paragraphs\": %i", file_stats.paragraphs);
    }
}

/**
 * \brief             Prints the stats of the file in a web page
 */
void
web_stats() {
    FILE* stats_json = fopen("web-template/data/stats.json", "w");
    json_stats(stats_json);
}
