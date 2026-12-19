# TF-IDF Search Engine (C++)

> **Self-made demo / sample project** — built by me to demonstrate C++
> and information-retrieval skills. It is not client work, and the sample
> documents are invented.

A small text search engine: it builds an **inverted index** over a folder
of `.txt` documents and ranks results with **TF-IDF** scoring. C++17,
standard library only (uses `std::filesystem`).

## Build

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o search_engine main.cpp
# or: make
```

## Usage

```bash
./search_engine sample_docs "espresso coffee brewing"
./search_engine sample_docs "python automation" --top 3
```

Example output (`sample_output.txt`):

```
Indexed 5 documents, ... unique terms.
Results for "espresso coffee brewing":
  1. coffee.txt  (score ...)
```

## How it works

- Tokenizer: lowercase alphanumeric tokens, stopwords removed.
- Inverted index: term → list of (document, term count).
- Score = Σ tf × idf, where tf = count / document length and
  idf = log((N+1)/(df+1)) + 1 (smoothed), so rare, specific terms
  outweigh common ones.

## Tests

```bash
bash test_search.sh   # or: make test
```

Asserts that known queries rank the expected document first
(coffee, Python automation, space, cooking, football) and that an
unknown query returns no results instead of crashing.

## Limitations

Exact token matching only — no stemming, synonyms, or phrase queries.
The index is rebuilt in memory on each run (fine for small collections).
