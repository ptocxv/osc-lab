#ifndef _CONNMGR_H_
#define _CONNMGR_H_

#include "config.h"
#include "sbuffer.h"

typedef struct {
    int port;
    int max_conn;
    sbuffer_t *buffer;
} connmgr_args_t;

void *connmgr(void *arg);

#endif  // _CONNMGR_H_

