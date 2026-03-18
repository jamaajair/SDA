# SDA — Structures de Données et Algorithmes

**BAC2 — Université de Liège, 2022**
**Auteurs:** Dario Rinallo & Jamaa Jair

Three programming projects covering selection algorithms, dictionary data structures, and time series similarity.

---

## Projet 1 — Selection Algorithms (78.5/100)

Implements and compares four algorithms for finding the k-th smallest element in an array:

| File | Algorithm | Complexity |
|---|---|---|
| `QuickSelect.c` | Randomized quickselect | O(n) avg |
| `MedianOfMedians.c` | Deterministic median-of-medians | O(n) worst |
| `SelectByHeapsort.c` | Heap-based selection | O(n log n) |
| `SelectByQuicksort.c` | Full sort + index | O(n log n) |

---

## Projet 2 — Scrabble Dictionary (77.25/100)

Finds the longest valid Scrabble word formable from a given set of letters. Three implementations with increasing efficiency:

- **`ListScrabble.c`** — Linear search over a linked list dictionary
- **`DictScrabble.c`** — Hash table with sorted-letter keys; generates letter subsets largest-first
- **`TrieScrabble.c`** — Trie-based dictionary lookup

Supporting data structures:
- **`HashTable.c`** — Separate chaining, dynamic resizing (load factor 0.7), polynomial rolling hash
- **`Trie.c`** — Prefix tree for efficient string storage and retrieval

---

## Projet 3 — Time Series Nearest Neighbours (85.0/100)

Finds the k most similar sketches to a query using Dynamic Time Warping (DTW) as the distance metric.

- **`DynamicTimeWarping.c`** — DP cost matrix over 2D point sequences; Manhattan distance
- **`NearestNeighbours.c`** — k-NN search with early termination when current distance exceeds k-th best
- **`BoundedPriorityQueue.c`** — Max-heap of fixed capacity to track top-k distances efficiently

Report: `Projet 3/Rapport_projet__Programmation_dynamique.pdf`
