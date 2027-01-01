#ifndef PROCESSE_H
#define PROCESSE_H

#include "Queue.h"
#include "memory.h"
#include "thread.h"


#define mapping_index_1 1022
#define mapping_index_2 1021
#define user_heap_limit mapping_index_2 * mb4

struct VM_area;
struct Heap_header;
struct Thread;

typedef enum {
    ALIVE,
    DEAD
} Processe_state;


typedef struct Process {

    long id;
    unsigned int pde_physical_address;//כתובת פיזית לעידכון  מיפוי הדפים בהחלפת תהליך
    Queue_s* threads;

    struct VM_area* vma;

    struct Process* parent;
    Heap_header* heap;
    unsigned int heap_start;
    Processe_state state;

} Process;

extern Process* kernel_process;
extern Queue_s* processe_q;

unsigned int get_cr3();

typedef void (*thread_entry_t)(); // מצביעה לפונקציה שמקבלת כמות משתנה של פרמטרים ולא מחזירה כלום

struct Thread* _create_process(thread_entry_t entery_point, ...);

#define create_processe(entery_point, ...) _create_process((thread_entry_t)entery_point, ##__VA_ARGS__, __UINT32_MAX__)

void set_process_state(Process* p, Processe_state state);
int kill_process(Process* p);
Process* get_process_by_id(long id);
void kill_process_idle();
int kill_process(Process* p);
void free_process(Process* p);
void print_process_info(Process* p);
void print_all_processes_info();

#endif