# Binary Search Trees in C

A binary search tree library in C, with test drivers and a performance analysis of how a tree's shape affects search cost. Written for ECE 2230 at Clemson University (Fall 2025).

## Features

- Insert, search and remove by integer key, including removing nodes with two children
- Comparison counts for each operation, to measure search cost
- Internal path length, to compare measured search costs with the expected ones
- Lookup of the level where a key is stored, or where it would be inserted
- Drivers that build optimal, random and poorly ordered trees and search them

## Build and run

You need Linux with GCC and Make.

```sh
git clone https://github.com/jacobrdaniel/jacobrdaniel-binary-trees.git
cd jacobrdaniel-binary-trees
make
./lab5 -u 1             # insert and remove keys, printing the tree at each step
./lab5 -r -w 10 -t 1000 # 1,000 searches in a random 10-level tree
```

| Option | What it does |
|---|---|
| `-u N` | Run unit driver `N`, from 0 to 10 |
| `-o`, `-r`, `-p` | Search an optimal, random or poorly ordered tree |
| `-q` | Search a minimal AVL (Fibonacci) tree |
| `-e` | Mix random inserts and removals, then search |
| `-w N` | Set the tree size in levels (default 16) |
| `-t N` | Set the number of trials (default 100,000) |
| `-s N` | Set the random seed |
| `-v` | Print each step; best with a small `-w` and `-t` |

For unit drivers 7, 9 and 10, add a small size such as `-w 4`.

## Using the library

```c
#include <stdio.h>
#include <stdlib.h>
#include "tree.h"

int main(void)
{
    tree_t *tree = tree_construct();

    data_t *value = malloc(sizeof(data_t));
    *value = 42;
    tree_insert(tree, 10, value);        /* 1 if added, 0 if the key was replaced */

    data_t *found = tree_search(tree, 10);
    printf("%d, comparisons: %d\n", *found, tree_stats(tree));

    free(tree_remove(tree, 10));         /* the caller frees removed data */
    tree_destruct(tree);
    return 0;
}
```

Keys must be zero or greater. Data must be allocated with `malloc`, because the tree frees it when a key is replaced or the tree is destroyed. The full interface is in [tree.h](tree.h).

## Results

Average comparisons per search in a tree of 65,535 keys, from `./lab5 -o`, `./lab5 -r` and `./lab5 -p`:

| Tree shape | Key found | Key not found |
|---|---:|---:|
| Optimal | 29.0 | 32.0 |
| Random | 38.7 | 41.8 |
| Poorly ordered | 270.0 | 273.3 |

The [performance analysis](jrdnl_ECE2230_MP5_PerfDoc.pdf) plots search cost against tree size and compares it with theory. The [test document](jrdnl_ECE2230_MP5_TestDoc.pdf) explains the custom drivers.

## Files

| File | Contents |
|---|---|
| `tree.c`, `tree.h` | The library |
| `lab5.c` | Test drivers. Most came with the course; drivers 9 and 10 are my own |

## License

[MIT](LICENSE)
