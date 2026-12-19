#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "print_stats.h"
#include "textmeter.h"

int byte_finder(const int character);
int count_words(FILE* file);
const char* evaluate_readability(float* readability);
void print_stats(char* args[], int argc);
bool verify_flag(char* arg);
bool init(void);

stats_t file_stats;
stats_present_t stats_present;

int
main(int argc, char* argv[]) {
    FILE* file = NULL;
    char *arg = argv[0], *previous_arg = "";

    if (init() != true) {
        printf("Failed initialization\n");
        return 1;
    }

    if (argc < 2) {
        fprintf(stderr, "Usage: ./tm <file> [options]\n");
        return 1;
    }

    for (int idx = 1; idx < argc; idx++) {
        arg = argv[idx];
        if (strcmp(arg, "-h") == 0 || strcmp(arg, "--help") == 0) {
            previous_arg = arg;
            printf("Usage: ./tm <file> [options]\n\nOPTIONS\n"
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
        stats_present = (stats_present_t){
            .words = true,
            .coleman_liau = true,
            .paragraphs = true,
            .sentences = true,
        };
        print_stats(NULL, 4);
        printf("\nTip: You can do | ./tm <file> [option] | if you want to "
               "select the stats to show\n");
    } else {
        print_stats(argv, argc);
    }

    fclose(file);
    return 0;
}

bool
init(void) {
    file_stats = (stats_t){
        .characters = 0,
        .words = 0,
        .lines = 1,
        .sentences = 0,
        .paragraphs = 0,
        .ari = 0,
        .coleman_liau = 0,
        .avg_char_per_word = 0,
        .avg_word_per_sentence = 0,
    };

    stats_present = (stats_present_t){
        .characters = false,
        .words = false,
        .lines = false,
        .sentences = false,
        .paragraphs = false,
        .ari = false,
        .coleman_liau = false,
    };

    return true;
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
    if (args != NULL) {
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
