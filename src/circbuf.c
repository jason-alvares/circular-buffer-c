#include "circbuf.h"

cb_status_t cb_init(circbuf_t *cb, uint8_t *storage, size_t capacity)
{
    /* NULL pointer or zero capacity: nothing valid to set up */
    if (cb == NULL || storage == NULL || capacity == 0) {
        return CB_ERR_NULL;
    }

    cb->storage  = storage;
    cb->capacity = capacity;
    cb->head     = 0;
    cb->tail     = 0;
    cb->count    = 0;
    return CB_OK;
}

cb_status_t cb_push(circbuf_t *cb, uint8_t data)
{
    if (cb == NULL) {
        return CB_ERR_NULL;
    }
    if (cb->count == cb->capacity) {
        return CB_ERR_FULL;
    }

    cb->storage[cb->head] = data;
    cb->head = (cb->head + 1) % cb->capacity;
    cb->count++;
    return CB_OK;
}

cb_status_t cb_pop(circbuf_t *cb, uint8_t *data)
{
    if (cb == NULL || data == NULL) {
        return CB_ERR_NULL;
    }
    if (cb->count == 0) {
        return CB_ERR_EMPTY;
    }

    *data = cb->storage[cb->tail];
    cb->tail = (cb->tail + 1) % cb->capacity;
    cb->count--;
    return CB_OK;
}

int cb_is_full(const circbuf_t *cb)
{
    return (cb != NULL) && (cb->count == cb->capacity);
}

int cb_is_empty(const circbuf_t *cb)
{
    return (cb == NULL) || (cb->count == 0);
}

size_t cb_count(const circbuf_t *cb)
{
    return (cb == NULL) ? 0 : cb->count;
}

size_t cb_free_space(const circbuf_t *cb)
{
    return (cb == NULL) ? 0 : (cb->capacity - cb->count);
}
