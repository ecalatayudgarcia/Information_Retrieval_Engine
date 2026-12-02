# Information Retrieval Engine

A small search engine in C++, built in three stages for the *Explotación de la Información* course.

- `tokenizador/` – splits text into tokens (handles URLs, emails, acronyms, hyphenated words, decimals).
- `indexador/` – builds an inverted index on top of the tokenizer, with stopwords and Porter stemming (Spanish/English). The index can be saved to and loaded from disk.
- `buscador/` – runs queries against the index and ranks documents with DFR or BM25.

Each stage includes the code from the previous one.

## Build

Each directory has its own makefile:

```sh
cd buscador
make            # builds ./buscador from src/main.cpp
make trec       # builds the TREC evaluation runner
```

## Tests

Test cases live in `src/*.cpp`, with expected output in `src/*.cpp.sal`. Run them with:

```sh
./corrigeAlumno.sh
```

## Evaluation

`buscador/trec_eval.sh` scores the search output with `trec_eval` (not included).
