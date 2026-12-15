git add README.md
git commit -m "Fix cb_free_space row in README API table"
git push -u origin docs/fix-api-row# circular-buffer-c

A fixed-size circular (ring) buffer for bytes, written in C. It uses no dynamic memory: the caller supplies the storage array, which is how buffers are usually done on microcontrollers.

## Build and test

```bash
make test
```

Expected output: `All tests passed (38 checks)`

Requires `gcc` and `make`. Run `make clean` to delete build output.

## Usage

```c
#include "circbuf.h"

uint8_t store[3];
circbuf_t cb;
uint8_t out;

cb_init(&cb, store, 3);

cb_push(&cb, 7);
cb_push(&cb, 8);
cb_push(&cb, 9);        /* buffer is now full */
cb_push(&cb, 5);        /* returns CB_ERR_FULL, nothing changes */

cb_pop(&cb, &out);      /* out == 7 (first in, first out) */
cb_push(&cb, 5);        /* succeeds: reuses the freed slot */
```

## API

| Function | Description |
|---|---|
| `cb_init(cb, storage, capacity)` | Set up a buffer on top of the caller's array |
| `cb_push(cb, data)` | Add a byte; `CB_ERR_FULL` if there is no room |
| `cb_pop(cb, &data)` | Remove the oldest byte; `CB_ERR_EMPTY` if there is none |
| `cb_is_full(cb)` / `cb_is_empty(cb)` | Return 1 or 0 |
| `cb_count(cb)` | Number of bytes currently stored |
| `cb_free_space(cb)`  | No of bytes that can still be pushed (capacity − count); e.g. capacity 3 with 1 stored returns 2 |

functions that can fail return a `cb_status_t`: `CB_OK`, `CB_ERR_NULL`, `CB_ERR_FULL` or `CB_ERR_EMPTY`.

## How it works

The buffer keeps three numbers: `head` (next write index), `tail` (next read index) and `count` (items stored). Both indexes wrap with `(index + 1) % capacity`.

Example with capacity 3:

| Operation | head | tail | count | storage |
|---|---|---|---|---|
| start | 0 | 0 | 0 | `[_, _, _]` |
| push 7, 8, 9 | 0 (wrapped) | 0 | 3 | `[7, 8, 9]` |
| pop (returns 7) | 0 | 1 | 2 | `[7, 8, 9]` |
| push 5 | 1 | 1 | 3 | `[5, 8, 9]` |

## Project layout

```
include/circbuf.h      public interface
src/circbuf.c          implementation
tests/test_circbuf.c   unit tests
Makefile               build and test commands
```

## License

MIT
