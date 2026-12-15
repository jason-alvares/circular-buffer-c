#ifndef CIRCBUF_H
#define CIRCBUF_H

#include <stdint.h>
#include <stddef.h>

/* Result codes returned by the buffer functions */
typedef enum {
    CB_OK = 0,
    CB_ERR_NULL,    /* a NULL pointer was passed in */
    CB_ERR_FULL,    /* cannot push: buffer is full */
    CB_ERR_EMPTY    /* cannot pop: buffer is empty */
} cb_status_t;

/* The buffer's bookkeeping */
typedef struct {
    uint8_t *storage;   /* the array that holds the data */
    size_t   capacity;  /* total number of slots */
    size_t   head;      /* index of the next write */
    size_t   tail;      /* index of the next read */
    size_t   count;     /* number of items currently stored */
} circbuf_t;

/* Set up a buffer that uses the caller's array as its storage */
cb_status_t cb_init(circbuf_t *cb, uint8_t *storage, size_t capacity);

/* Add one byte at the head */
cb_status_t cb_push(circbuf_t *cb, uint8_t data);

/* Remove the oldest byte from the tail and store it in *data */
cb_status_t cb_pop(circbuf_t *cb, uint8_t *data);

/* Query helpers: return 1 for yes, 0 for no */
int    cb_is_full(const circbuf_t *cb);
int    cb_is_empty(const circbuf_t *cb);
size_t cb_count(const circbuf_t *cb);
size_t cb_free_space(const circbuf_t *cb);

#endif /* CIRCBUF_H */
