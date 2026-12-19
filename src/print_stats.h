/**
 * \file              print_stats.h
 * \brief             Print stats functions
 */

/*
 * MIT License
 *
 * Copyright (c) 2026 amadevcode
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of this software and
 * associated documentation files (the "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the
 * following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all copies or substantial
 * portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT
 * LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO
 * EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
 * USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 * This file is part of Text meter.
 */

#ifndef PRINT_STATS_HDR_H
#define PRINT_STATS_HDR_H

#include <stdbool.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \brief             All stats of the file
 *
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
 *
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

extern stats_t file_stats;
extern stats_present_t stats_present;

void csv_stats(FILE* file);
void json_stats(FILE* file);
void terminal_stats(void);
void text_stats(FILE* file);
void web_stats(void);
void yaml_stats(FILE* file);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* PRINT_STATS_HDR_H */
