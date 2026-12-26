/**
 * \author {AUTHOR}
 */

#include <stdlib.h>
#include <stdio.h>
#include "sbuffer.h"

#include <pthread.h>
#include <stdbool.h>

/**
 * basic node for the buffer, these nodes are linked together to create the buffer
 */
typedef struct sbuffer_node {
    struct sbuffer_node *next;  /**< a pointer to the next node*/
    sensor_data_t data;         /**< a structure containing the data */
    bool datamgr_read;
    bool storagemgr_read;

} sbuffer_node_t;

/**
 * a structure to keep track of the buffer
 */
struct sbuffer {
    sbuffer_node_t *head;       /**< a pointer to the first node in the buffer */
    sbuffer_node_t *tail;       /**< a pointer to the last node in the buffer */
};

pthread_mutex_t sbMutex; // buffer mutex, guarantee only one access to the buffer at a time
pthread_cond_t sbCondvar; // condition variable - "buffer is empty?"

int sbuffer_init(sbuffer_t **buffer) {
    *buffer = malloc(sizeof(sbuffer_t));
    if (*buffer == NULL) return SBUFFER_FAILURE;
    (*buffer)->head = NULL;
    (*buffer)->tail = NULL;

    pthread_mutex_init(&sbMutex, NULL);
    pthread_cond_init(&sbCondvar, NULL);

    return SBUFFER_SUCCESS;
}

int sbuffer_free(sbuffer_t **buffer) {
    sbuffer_node_t *dummy;
    if ((buffer == NULL) || (*buffer == NULL)) {
        return SBUFFER_FAILURE;
    }

    pthread_mutex_lock(&sbMutex);

    while ((*buffer)->head) {
        dummy = (*buffer)->head;
        (*buffer)->head = (*buffer)->head->next;
        free(dummy);
    }

    pthread_mutex_unlock(&sbMutex);

    pthread_mutex_destroy(&sbMutex);
    pthread_cond_destroy(&sbCondvar);

    free(*buffer);
    *buffer = NULL;
    return SBUFFER_SUCCESS;
}

int sbuffer_remove(sbuffer_t *buffer) {   
    sbuffer_node_t *dummy;
    if (buffer == NULL) return SBUFFER_FAILURE;
    
    pthread_mutex_lock(&sbMutex);

    while(buffer->head != NULL && buffer->head->datamgr_read == true && buffer->head->storagemgr_read == true){
        dummy = buffer->head;
        if (buffer->head == buffer->tail) // buffer has only one node
        {
            buffer->head = buffer->tail = NULL;
        } else  // buffer has many nodes empty
        {
            buffer->head = buffer->head->next;
        }
        free(dummy);
    }

    if(buffer->head != NULL && buffer->head->data.id == 0 && buffer->head->data.value == 0 && buffer->head->data.ts == 0){ // end-of-stream marker (EOS)
        pthread_cond_broadcast(&sbCondvar);  // ensure all reader threads wake up and detect EOS
        pthread_mutex_unlock(&sbMutex);
        return SBUFFER_NO_DATA;
    }

    pthread_mutex_unlock(&sbMutex);

    return SBUFFER_SUCCESS;
}

int sbuffer_insert(sbuffer_t *buffer, sensor_data_t *data) {
    sbuffer_node_t *dummy;
    if (buffer == NULL) return SBUFFER_FAILURE;
    dummy = malloc(sizeof(sbuffer_node_t));
    if (dummy == NULL) return SBUFFER_FAILURE;
    dummy->data = *data;
    dummy->next = NULL;
    dummy->datamgr_read = false;
    dummy->storagemgr_read = false;

    pthread_mutex_lock(&sbMutex);

    if (buffer->tail == NULL) // buffer empty (buffer->head should also be NULL
    {
        buffer->head = buffer->tail = dummy;
    } else // buffer not empty
    {
        buffer->tail->next = dummy;
        buffer->tail = buffer->tail->next;
    }

    pthread_cond_broadcast(&sbCondvar);
    pthread_mutex_unlock(&sbMutex);

    return SBUFFER_SUCCESS;
}

int sbuffer_read(sbuffer_t *buffer, sensor_data_t *data, sbuffer_consumer_t consumer){
    if (buffer == NULL) return SBUFFER_FAILURE;

    pthread_mutex_lock(&sbMutex);
    sbuffer_node_t *node_curr = NULL;

    do{
        node_curr = buffer->head;

        while(node_curr != NULL){ // finding the unread node
            if(consumer == datamgr && node_curr->datamgr_read == false) break;
            if(consumer == storagemgr && node_curr->storagemgr_read == false) break;
            node_curr = node_curr->next;
        }
        if(node_curr == NULL) pthread_cond_wait(&sbCondvar, &sbMutex);
    }while(node_curr == NULL);

    *data = node_curr->data;

    if(consumer == datamgr) node_curr->datamgr_read = true;
    else if(consumer == storagemgr) node_curr->storagemgr_read = true;

    pthread_mutex_unlock(&sbMutex);

    if(data->id == 0 && data->value == 0 && data->ts == 0) return SBUFFER_NO_DATA;

    return SBUFFER_SUCCESS;
}
