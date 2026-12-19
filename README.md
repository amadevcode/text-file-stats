# The Text meter Project

[![License: MIT](https://img.shields.io/badge/license-MIT-blue)](LICENSE)

Text meter is a software written in c that can display some stats of any text file. It displays infos like the file total number of words or the file words average characters.

<img src="docs/usage.png" alt="Screenshot of Text meter in action" width=500>

## Compilation

```
make
```
OR
```
gcc -Wall -Wextra src/main.c src/print_stats.c -o tm -lm
```

## Usage

```bash
./tm <file> [options]
```

## Contributing

Pull requests are welcome. For bigger changes, please open an issue first
so we can discuss what you'd like to change.
See [CONTRIBUTING.md](CONTRIBUTING.md) for details.

## Updates

See [ROADMAP.md](docs/ROADMAP.md) for future updates.
See [CHANGELOG.md](CHANGELOG.md) for previous updates.

## License

[MIT](LICENSE)