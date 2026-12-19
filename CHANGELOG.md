# Changelog

All notable changes to this project will be documented in this file.

## [2.1.0] - 2026-12-18

### Added
- Added a struct with all new modes.
- Added a verify flag function to detect the used flags.
- Added a struct `stat_present` to indicate which stat is present or not.
- Added printing functions that shows stats by different manners: terminal (default), csv, json, text, yaml and web.
- Added a dynamic web interface that shows all the stats of the file.
- Added a main header file.
- Added a Makefile to build textmeter.

### Changed
- Added new modes in `--help` flag options.
- Divide main flag/file detector in smaller conditions.
- Divide [main.c](src/main.c) into multiple files.
- Name of the project becoming Text meter.

### Fixed
- Fixed segmentation fault caused by non-initialized variables.
- Display stats when no arguments are given.

## [2.0.2] - 2026-12-13

### Fixed
- Verification of args better order.
- Stop counting every space like a newline.
- Change `byte_finder` to take an int like argument.
- Initialize `previous_character` to 0 to avoid strange comparisons.

## [2.0.1] - 2026-12-13

### Added
- Added [src](src/) folder for source files.

### Changed
- Refining changelog.
- Moving [main.c](src/main.c) in [src](src/).
- Changing command in [README](README.md), because [main.c](src/main.c) location changed.

### Fixed
- Blocking ARI formula possible `inf` or `nan` result.

## [2.0.0] - 2026-12-13

### Added
- Adding `--help` flag.

### Changed
- Printing errors in stderr.
- Switch to GNU-style flags.

### Fixed
- Fixed segmentation fault caused by a `NULL` value in an array.

## [1.1.1] - 2026-12-12

### Changed
- Switching the program to the MaJerle style.

### Fixed
- Words with dashes counted too many times.
- Words only with dashes are counted.
- Negative number of words.

## [1.1.0] - 2026-12-07

### Added
- Make stats optional.
- Show default stats and usage tip when no options are given.

### Changed
- Added `print_stats` function for better readability and clean up the main function.
- Changed `total` variable to `file_stats` with all of the stats of the file.

### Fixed
- Added `-lm` in the compilation command in [README](README.md).

## [1.0.1] - 2026-12-06

### Fixed
- `previous_character` possible crash.
- Several consecutive dots causing several detected sentences.
- Correcting paragraph count bug with spaces.
- Refined conditions.

## [1.0.0] - 2026-12-06

### Added
- CLI analysis tool reading a text file (`./stats file.txt`) with basic error handling on arguments and file opening.
- Word, UTF-8 character (`byte_finder`), line, sentence, and paragraph counting (`count_words`, `stats_t`).
- Readability scoring using ARI and Coleman-Liau formulas normalized to a 0–100 scale (`evaluate_readability`).
- Project setup with [.gitignore](.gitignore) and [.clangformat](.clang-format).

### Changed
- Inverted readability score scale so higher values represent easier texts and lower values represent harder texts.

### Fixed
- Clamped out-of-range scores, `NaN`, and infinity values when division by zero or short/empty inputs occur.
- Refined paragraph counting on multi-line breaks, trailing newlines, and empty or whitespace-only inputs.