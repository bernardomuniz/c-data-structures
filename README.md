# libprg: Data Structures in C

![C](https://img.shields.io/badge/C-11-A8B9CC?logo=c&logoColor=black)
![CMake](https://img.shields.io/badge/build-CMake%20%7C%20Make-064F8C?logo=cmake&logoColor=white)

A small C library with classic data structures, all storing strings (`char *`): array list, linked list, queue, stack, hash table and binary search tree.

Built during the **Programming II** course of the Telecommunications Engineering program at IFSC São José. The course provided the project template and the header files that define the API. The implementations are mine.

## Data structures

| Header | Structure | Implementation | Main operations |
|---|---|---|---|
| [`lista_linear.h`](libprg/src/include/libprg/lista_linear.h) | Array list | Dynamic array, doubles its capacity when full | add, remove, search, get, sort |
| [`lista.h`](libprg/src/include/libprg/lista.h) | Linked list | Singly linked, with head and tail pointers | add, insert at position, remove, search, sort, reverse, shuffle |
| [`fila.h`](libprg/src/include/libprg/fila.h) | Queue | Circular buffer (16 slots) | enqueue, dequeue, front, back |
| [`pilha.h`](libprg/src/include/libprg/pilha.h) | Stack | Array (16 slots) | push, pop, top |
| [`thash.h`](libprg/src/include/libprg/thash.h) | Hash table | 31 buckets, separate chaining with growable arrays of key/value pairs | add/update, get, remove, contains, list keys and values |
| [`apb.h`](libprg/src/include/libprg/apb.h) | Binary search tree | Linked nodes | add, search, in/pre/post-order traversal |

Function names are in Portuguese (`cria` = create, `adiciona` = add, `remove` = remove, `procura` = search, `obtem` = get, `destroi` = destroy).

Notes:

- The structures store copies of the strings (`strdup`). Values returned by `fila_remove` and `pilha_remove` belong to the caller, who must `free` them.
- The BST stores larger keys in the left subtree, so the in-order traversal returns the keys in **descending** order.
- Some BST operations declared in `apb.h` are not implemented yet: remove, height, size, destroy, min/max, range queries, breadth-first traversal and balancing. The same goes for `lista_substitui`, `lista_remove_final`, `lista_linear_remove_ultimo` and the hash table iterator (`thash_inicia_iteracao`, `thash_proximo`).

## Example

```c
#include <stdio.h>
#include <libprg/libprg.h>

int main(void) {
    thash_t *ages = thash_cria();
    thash_adiciona(ages, "alice", "31");
    thash_adiciona(ages, "bob", "27");

    printf("bob: %s\n", thash_obtem(ages, "bob"));   // bob: 27

    pilha_t *stack = pilha_cria();
    pilha_adiciona(stack, "first");
    pilha_adiciona(stack, "second");
    printf("top: %s\n", pilha_topo(stack));         // top: second

    pilha_destroi(stack);
    thash_destroi(ages);
    return 0;
}
```

A complete program is in [`examples/hash_table_keys.c`](examples/hash_table_keys.c).

## Building

With **CMake** (3.21+):

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build      # runs the smoke tests
```

Or with **Make** and gcc:

```bash
make          # builds build/libprg.a and the example
make test     # builds and runs the smoke tests
```

## Using it in another CMake project

```cmake
include(FetchContent)
FetchContent_Declare(
  libprg
  GIT_REPOSITORY https://github.com/bernardomuniz/c-data-structures.git
  GIT_TAG        main
)
FetchContent_MakeAvailable(libprg)

target_link_libraries(your_app PRIVATE libprg)
```

## Tests

[`tests/smoke_test.c`](tests/smoke_test.c) exercises the implemented operations of every structure, including the edge cases: resizing, wrap-around of the circular queue, removing the tail of the linked list and removing keys from the hash table.

## License

[MIT](LICENSE). The project template is by Emerson Ribeiro de Mello.
