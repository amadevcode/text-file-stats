#include "print_stats.h"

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